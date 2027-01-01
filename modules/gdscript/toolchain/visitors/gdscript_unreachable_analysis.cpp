/**************************************************************************/
/*  gdscript_unreachable_analysis.cpp                                     */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "gdscript_unreachable_analysis.h"

namespace AST = GDScriptAST;

// Helpers
void UnreachableVisitor::node_is_unreachable(const AST::Node *p_node) {
	if (current_unreachable.start_node == nullptr) {
		current_unreachable.start_node = p_node;
		current_unreachable.function_name = current_function_name;
	}
	current_unreachable.end_node = p_node;
}

void UnreachableVisitor::push_current_unreachable() {
	if (current_unreachable.start_node != nullptr) {
		if (breaking_flow == UnreachableKind::PATTERN) {
			current_unreachable.unreachable_warning = GDScriptWarning::Code::UNREACHABLE_PATTERN;
		} else {
			current_unreachable.unreachable_warning = GDScriptWarning::Code::UNREACHABLE_CODE;
		}
		current_unreachable.unreachable_kind_string = unreachable_kind_as_string(breaking_flow);
		unreachable_list.push_back(current_unreachable);

		current_unreachable.start_node = nullptr;
		current_unreachable.end_node = nullptr;
	}
	// Visiting a breaking_flow node will set the kind for *next* statements.
	// So we always have to reset the unreachable kind, in case there's nothing after the node breaking the flow.
	breaking_flow = UnreachableKind::NONE;
}

/// Core Logic
// Necessary for error message precision
void UnreachableVisitor::visit_function(const AST::FunctionNode *p_function) {
	StringName previous_function_name = current_function_name;
	current_function_name = p_function->identifier != nullptr ? p_function->identifier->name : AnonymousName;
	HierarchicalWalkerConstVisitor::visit_function(p_function);
	current_function_name = previous_function_name;
}

void UnreachableVisitor::visit_suite(const AST::SuiteNode *p_suite) {
	if (breaking_flow == UnreachableKind::NONE) {
		HierarchicalWalkerConstVisitor::visit_suite(p_suite);
		push_current_unreachable();
	}
}

// Accumulates unreachable nodes, or visit their subtrees
void UnreachableVisitor::visit_statement(const AST::Node *p_statement) {
	if (breaking_flow != UnreachableKind::NONE) {
		node_is_unreachable(p_statement);
	} else {
		HierarchicalWalkerConstVisitor::visit_statement(p_statement);
	}
}

// Simple Unreachable triggers
void UnreachableVisitor::visit_break(const AST::BreakNode *p_break) {
	breaking_flow = UnreachableKind::BREAK;
}

void UnreachableVisitor::visit_continue(const AST::ContinueNode *p_continue) {
	breaking_flow = UnreachableKind::CONTINUE;
}

void UnreachableVisitor::visit_return(const AST::ReturnNode *p_return) {
	breaking_flow = UnreachableKind::RETURN;
}

void UnreachableVisitor::visit_match(const AST::MatchNode *p_match) {
	if (breaking_flow == UnreachableKind::NONE) {
		bool previous_is_last_pattern = is_last_pattern;
		is_last_pattern = false;
		HierarchicalWalkerConstVisitor::visit_match(p_match);
		is_last_pattern = previous_is_last_pattern;
		push_current_unreachable();
	}
}

void UnreachableVisitor::visit_match_branch(const AST::MatchBranchNode *p_match_branch) {
	if (is_last_pattern) {
		node_is_unreachable(p_match_branch);
		breaking_flow = UnreachableKind::PATTERN;
		return;
	}

	if (p_match_branch->has_wildcard) {
		HierarchicalWalkerConstVisitor::visit_match_branch(p_match_branch);
		is_last_pattern = true;
	}
}

void UnreachableVisitor::visit_if(const AST::IfNode *p_if) {
	if (breaking_flow == UnreachableKind::NONE) {
		if (!p_if->condition->is_constant) {
			HierarchicalWalkerConstVisitor::visit_if(p_if);
		} else {
			if (p_if->condition->reduced_value.booleanize()) {
				breaking_flow = UnreachableKind::UNSATISFIABLE;
				node_is_unreachable(p_if->false_block);
			} else {
				breaking_flow = UnreachableKind::UNSATISFIABLE;
				node_is_unreachable(p_if->true_block);
			}
			push_current_unreachable();
		}
	}
}

void UnreachableVisitor::visit_for(const AST::ForNode *p_for) {
	if (breaking_flow == UnreachableKind::NONE) {
		switch (p_for->list->type) {
			case AST::Node::ARRAY: {
				if (static_cast<const AST::ArrayNode *>(p_for->list)->elements.is_empty()) {
					breaking_flow = UnreachableKind::UNSATISFIABLE;
				}
				break;
			}
			case AST::Node::DICTIONARY: {
				if (static_cast<const AST::DictionaryNode *>(p_for->list)->elements.is_empty()) {
					breaking_flow = UnreachableKind::UNSATISFIABLE;
				}
				break;
			}
			default: {
			}
		}
		if (breaking_flow == UnreachableKind::NONE) {
			HierarchicalWalkerConstVisitor::visit_for(p_for);
		} else {
			node_is_unreachable(p_for);
			push_current_unreachable();
		}
	}
}

void UnreachableVisitor::visit_while(const AST::WhileNode *p_while) {
	if (breaking_flow == UnreachableKind::NONE) {
		if (p_while->condition->is_constant && !p_while->condition->reduced_value.booleanize()) {
			breaking_flow = UnreachableKind::UNSATISFIABLE;
			node_is_unreachable(p_while);
			push_current_unreachable();
		} else {
			HierarchicalWalkerConstVisitor::visit_while(p_while);
		}
	}
}
