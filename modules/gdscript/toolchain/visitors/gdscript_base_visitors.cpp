/**************************************************************************/
/*  gdscript_base_visitors.cpp                                            */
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

#include "gdscript_base_visitors.h"

namespace AST = GDScriptAST;

void BaseVisitor::visit_tree(const AST::Node *p_node) {
	p_node->accept_visitor(this);
}

BaseVisitor::~BaseVisitor() {}

void NodeWalkerVisitor::visit_annotation(const AST::AnnotationNode *p_annotation) {
	visit_node(p_annotation);
	for (uint32_t i = 0; i < p_annotation->arguments.size(); ++i) {
		p_annotation->arguments[i]->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_array(const AST::ArrayNode *p_array) {
	visit_expression(p_array);
	for (uint32_t i = 0; i < p_array->elements.size(); i++) {
		p_array->elements[i]->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_assert(const AST::AssertNode *p_assert) {
	visit_node(p_assert);
	p_assert->condition->accept_visitor(this);
	if (p_assert->message != nullptr) {
		p_assert->message->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_assignable(const AST::AssignableNode *p_assignable) {
	visit_node(p_assignable);
	p_assignable->identifier->accept_visitor(this);
	if (p_assignable->datatype_specifier != nullptr) {
		p_assignable->datatype_specifier->accept_visitor(this);
	}
	if (p_assignable->initializer != nullptr) {
		p_assignable->initializer->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_assignment(const AST::AssignmentNode *p_assignment) {
	p_assignment->assignee->accept_visitor(this);
	p_assignment->assigned_value->accept_visitor(this);
}

void NodeWalkerVisitor::visit_await(const AST::AwaitNode *p_await) {
	visit_expression(p_await);
	p_await->to_await->accept_visitor(this);
}

void NodeWalkerVisitor::visit_binary_op(const AST::BinaryOpNode *p_binary_op) {
	visit_expression(p_binary_op);
	p_binary_op->left_operand->accept_visitor(this);
	p_binary_op->right_operand->accept_visitor(this);
}

void NodeWalkerVisitor::visit_break(const AST::BreakNode *p_break) {
	visit_node(p_break);
}

void NodeWalkerVisitor::visit_breakpoint(const AST::BreakpointNode *p_breakpoint) {
	visit_node(p_breakpoint);
}

void NodeWalkerVisitor::visit_call(const AST::CallNode *p_call) {
	visit_expression(p_call);
	if (p_call->callee != nullptr) {
		p_call->callee->accept_visitor(this);
	}
	for (uint32_t i = 0; i < p_call->arguments.size(); i++) {
		p_call->arguments[i]->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_cast(const AST::CastNode *p_cast) {
	visit_expression(p_cast);
	p_cast->operand->accept_visitor(this);
	p_cast->cast_type->accept_visitor(this);
}

void NodeWalkerVisitor::visit_members(const AST::ClassNode *p_class) {
	for (const AST::ClassNode::Member &m : p_class->members) {
		switch (m.type) {
			case AST::ClassNode::Member::CLASS:
				m.m_class->accept_visitor(this);
				break;
			case AST::ClassNode::Member::VARIABLE:
				m.variable->accept_visitor(this);
				break;
			case AST::ClassNode::Member::CONSTANT:
				m.constant->accept_visitor(this);
				break;
			case AST::ClassNode::Member::SIGNAL:
				m.signal->accept_visitor(this);
				break;
			case AST::ClassNode::Member::FUNCTION:
				m.function->accept_visitor(this);
				break;
			case AST::ClassNode::Member::ENUM:
				m.m_enum->accept_visitor(this);
				break;
			case AST::ClassNode::Member::ENUM_VALUE:
				break; // Nothing. Will be visited by enum.
			case AST::ClassNode::Member::GROUP:
				break; // Nothing. Groups are only used by inspector.
			case AST::ClassNode::Member::UNDEFINED:
				break;
		}
	}
}

void NodeWalkerVisitor::visit_class(const AST::ClassNode *p_class) {
	visit_node(p_class);
	for (const AST::AnnotationNode *E : p_class->annotations) {
		E->accept_visitor(this);
	}
	if (p_class->identifier != nullptr) {
		p_class->identifier->accept_visitor(this);
	}
	visit_members(p_class);
}

void NodeWalkerVisitor::visit_constant(const AST::ConstantNode *p_constant) {
	visit_assignable(p_constant); // superclass
}

void NodeWalkerVisitor::visit_continue(const AST::ContinueNode *p_continue) {
	visit_node(p_continue);
}

void NodeWalkerVisitor::visit_dictionary(const AST::DictionaryNode *p_dictionary) {
	visit_expression(p_dictionary);
	for (const AST::DictionaryNode::Pair &element : p_dictionary->elements) {
		element.key->accept_visitor(this);
		element.value->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_expression(const AST::ExpressionNode *p_expression) {
	visit_node(p_expression);
}

void NodeWalkerVisitor::visit_enum(const AST::EnumNode *p_enum) {
	visit_node(p_enum);
	if (p_enum->identifier != nullptr) {
		p_enum->identifier->accept_visitor(this);
	}
	for (const AST::EnumNode::Value &item : p_enum->values) {
		item.identifier->accept_visitor(this);
		if (item.custom_value != nullptr) {
			item.custom_value->accept_visitor(this);
		}
	}
}

void NodeWalkerVisitor::visit_for(const AST::ForNode *p_for) {
	visit_node(p_for);
	p_for->variable->accept_visitor(this);
	if (p_for->datatype_specifier) {
		p_for->datatype_specifier->accept_visitor(this);
	}
	p_for->list->accept_visitor(this);
	p_for->loop->accept_visitor(this);
}

void NodeWalkerVisitor::visit_function(const AST::FunctionNode *p_function) {
	visit_node(p_function);
	for (const AST::AnnotationNode *E : p_function->annotations) {
		E->accept_visitor(this);
	}
	if (p_function->identifier) {
		p_function->identifier->accept_visitor(this);
	}
	for (uint32_t i = 0; i < p_function->parameters.size(); i++) {
		p_function->parameters[i]->accept_visitor(this);
	}
	if (p_function->rest_parameter) {
		p_function->rest_parameter->accept_visitor(this);
	}
	if (p_function->return_type) {
		p_function->return_type->accept_visitor(this);
	}
	p_function->body->accept_visitor(this);
}

void NodeWalkerVisitor::visit_get_node(const AST::GetNodeNode *p_get_node) {
	visit_expression(p_get_node);
}

void NodeWalkerVisitor::visit_if(const AST::IfNode *p_if) {
	visit_node(p_if);
	p_if->condition->accept_visitor(this);
	p_if->true_block->accept_visitor(this);
	if (p_if->false_block != nullptr) {
		p_if->false_block->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_identifier(const AST::IdentifierNode *p_identifier) {
	visit_expression(p_identifier);
}

void NodeWalkerVisitor::visit_lambda(const AST::LambdaNode *p_lambda) {
	visit_expression(p_lambda);
	p_lambda->function->accept_visitor(this);
}

void NodeWalkerVisitor::visit_match(const AST::MatchNode *p_match) {
	visit_node(p_match);
	p_match->test->accept_visitor(this);
	for (const AST::MatchBranchNode *branch : p_match->branches) {
		branch->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_literal(const AST::LiteralNode *p_literal) {
	visit_expression(p_literal);
}

void NodeWalkerVisitor::visit_match_branch(const AST::MatchBranchNode *p_match_branch) {
	visit_node(p_match_branch);
	for (uint32_t i = 0; i < p_match_branch->patterns.size(); i++) {
		p_match_branch->patterns[i]->accept_visitor(this);
	}
	p_match_branch->block->accept_visitor(this);
	if (p_match_branch->guard_body != nullptr) {
		p_match_branch->guard_body->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_parameter(const AST::ParameterNode *p_parameter) {
	visit_assignable(p_parameter); // superclass
}

void NodeWalkerVisitor::visit_pass(const AST::PassNode *p_pass) {
	visit_node(p_pass);
}

void NodeWalkerVisitor::visit_pattern(const AST::PatternNode *p_pattern) {
	visit_node(p_pattern);
	switch (p_pattern->pattern_type) {
		case AST::PatternNode::PT_LITERAL:
			p_pattern->literal->accept_visitor(this);
			break;
		case AST::PatternNode::PT_BIND:
			p_pattern->bind->accept_visitor(this);
			break;
		case AST::PatternNode::PT_EXPRESSION:
			p_pattern->expression->accept_visitor(this);
			break;
		case AST::PatternNode::PT_ARRAY:
			for (uint32_t i = 0; i < p_pattern->array.size(); i++) {
				p_pattern->array[i]->accept_visitor(this);
			}
			break;
		case AST::PatternNode::PT_DICTIONARY:
			for (uint32_t i = 0; i < p_pattern->dictionary.size(); i++) {
				AST::PatternNode::Pair element = p_pattern->dictionary[i];
				if (element.key != nullptr) {
					element.key->accept_visitor(this);
					if (element.value_pattern != nullptr) {
						element.value_pattern->accept_visitor(this);
					}
				}
			}
			break;
		case AST::PatternNode::PT_WILDCARD:
		case AST::PatternNode::PT_REST:
			break;
	}
}

void NodeWalkerVisitor::visit_preload(const AST::PreloadNode *p_preload) {
	visit_expression(p_preload);
	p_preload->path->accept_visitor(this);
}

void NodeWalkerVisitor::visit_return(const AST::ReturnNode *p_return) {
	visit_node(p_return);
	if (p_return->return_value != nullptr) {
		p_return->return_value->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_self(const AST::SelfNode *p_self) {
	visit_expression(p_self);
}

void NodeWalkerVisitor::visit_signal(const AST::SignalNode *p_signal) {
	visit_node(p_signal);
	p_signal->identifier->accept_visitor(this);
	for (const AST::ParameterNode *param : p_signal->parameters) {
		param->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_subscript(const AST::SubscriptNode *p_subscript) {
	visit_expression(p_subscript);
	p_subscript->base->accept_visitor(this);
	if (p_subscript->is_attribute) {
		p_subscript->attribute->accept_visitor(this);
	} else {
		if (p_subscript->index != nullptr) {
			p_subscript->index->accept_visitor(this);
		}
	}
}

void NodeWalkerVisitor::visit_suite(const AST::SuiteNode *p_suite) {
	visit_node(p_suite);
	for (const AST::Node *stmt : p_suite->statements) {
		visit_statement(stmt);
	}
}

void NodeWalkerVisitor::visit_statement(const AST::Node *p_node) {
	p_node->accept_visitor(this);
}

void NodeWalkerVisitor::visit_ternary_op(const AST::TernaryOpNode *p_ternary_op) {
	visit_expression(p_ternary_op);
	p_ternary_op->true_expr->accept_visitor(this);
	p_ternary_op->condition->accept_visitor(this);
	p_ternary_op->false_expr->accept_visitor(this);
}

void NodeWalkerVisitor::visit_type(const AST::TypeNode *p_type) {
	visit_node(p_type);
	for (uint32_t i = 0; i < p_type->type_chain.size(); i++) {
		p_type->type_chain[i]->accept_visitor(this);
	}
	for (uint32_t i = 0; i < p_type->container_types.size(); i++) {
		p_type->container_types[i]->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_type_test(const AST::TypeTestNode *p_type_test) {
	visit_expression(p_type_test);
	p_type_test->operand->accept_visitor(this);
	p_type_test->test_type->accept_visitor(this);
}

void NodeWalkerVisitor::visit_unary_op(const AST::UnaryOpNode *p_unary_op) {
	visit_expression(p_unary_op);
	p_unary_op->operand->accept_visitor(this);
}

void NodeWalkerVisitor::visit_variable(const AST::VariableNode *p_variable) {
	visit_assignable(p_variable); // superclass
	for (const AST::AnnotationNode *E : p_variable->annotations) {
		E->accept_visitor(this);
	}
	if (p_variable->getter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->getter->accept_visitor(this);
		} else {
			p_variable->getter_pointer->accept_visitor(this);
		}
	}
	if (p_variable->setter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->setter->accept_visitor(this);
		} else {
			p_variable->setter_pointer->accept_visitor(this);
		}
	}
}

void NodeWalkerVisitor::visit_while(const AST::WhileNode *p_while) {
	visit_node(p_while);
	p_while->condition->accept_visitor(this);
	p_while->loop->accept_visitor(this);
}

// TreeDumpVisitor
void TreeDumpVisitor::dump_node(const AST::Node *p_node) {
	switch (p_node->type) {
		case AST::Node::NONE:
			push_text("None");
			break;
		case AST::Node::ANNOTATION:
			push_text("Annotation");
			break;
		case AST::Node::ARRAY:
			push_text("Array");
			break;
		case AST::Node::ASSERT:
			push_text("Assert");
			break;
		case AST::Node::ASSIGNMENT:
			push_text("Assignment");
			break;
		case AST::Node::AWAIT:
			push_text("Await");
			break;
		case AST::Node::BINARY_OPERATOR:
			push_text("BinaryOperator");
			break;
		case AST::Node::BREAK:
			push_text("Break");
			break;
		case AST::Node::BREAKPOINT:
			push_text("Breakpoint");
			break;
		case AST::Node::CALL:
			push_text("Call");
			break;
		case AST::Node::CAST:
			push_text("Cast");
			break;
		case AST::Node::CLASS:
			push_text("Class");
			break;
		case AST::Node::CONSTANT:
			push_text("Constant");
			break;
		case AST::Node::CONTINUE:
			push_text("Continue");
			break;
		case AST::Node::DICTIONARY:
			push_text("Dictionary");
			break;
		case AST::Node::ENUM:
			push_text("Enum");
			break;
		case AST::Node::FOR:
			push_text("For");
			break;
		case AST::Node::FUNCTION:
			push_text("Function");
			break;
		case AST::Node::GET_NODE:
			push_text("GetNode");
			break;
		case AST::Node::IDENTIFIER:
			push_text("Identifier");
			break;
		case AST::Node::IF:
			push_text("If");
			break;
		case AST::Node::LAMBDA:
			push_text("Lambda");
			break;
		case AST::Node::LITERAL:
			push_text("Literal");
			break;
		case AST::Node::MATCH:
			push_text("Match");
			break;
		case AST::Node::MATCH_BRANCH:
			push_text("MatchBranch");
			break;
		case AST::Node::PARAMETER:
			push_text("Parameter");
			break;
		case AST::Node::PASS:
			push_text("Pass");
			break;
		case AST::Node::PATTERN:
			push_text("Pattern");
			break;
		case AST::Node::PRELOAD:
			push_text("Preload");
			break;
		case AST::Node::RETURN:
			push_text("Return");
			break;
		case AST::Node::SELF:
			push_text("Self");
			break;
		case AST::Node::SIGNAL:
			push_text("Signal");
			break;
		case AST::Node::SUBSCRIPT:
			push_text("Subscript");
			break;
		case AST::Node::SUITE:
			push_text("Suite");
			break;
		case AST::Node::TERNARY_OPERATOR:
			push_text("TernaryOperator");
			break;
		case AST::Node::TYPE:
			push_text("Type");
			break;
		case AST::Node::TYPE_TEST:
			push_text("TypeTest");
			break;
		case AST::Node::UNARY_OPERATOR:
			push_text("UnaryOperator");
			break;
		case AST::Node::VARIABLE:
			push_text("Variable");
			break;
		case AST::Node::WHILE:
			push_text("While");
			break;
		default:
			push_text("There be dragons");
	}
	push_line(vformat("(0x%x)", reinterpret_cast<uintptr_t>(p_node)));
	;
}

void TreeDumpVisitor::increase_indent() {
	indent_level++;
	indent = "";
	for (int i = 0; i < indent_level * 4; i++) {
		if (i % 4 == 0) {
			indent += "|";
		} else {
			indent += " ";
		}
	}
}

void TreeDumpVisitor::decrease_indent() {
	indent_level--;
	indent = "";
	for (int i = 0; i < indent_level * 4; i++) {
		if (i % 4 == 0) {
			indent += "|";
		} else {
			indent += " ";
		}
	}
}

void TreeDumpVisitor::push_line(const String &p_line) {
	if (!p_line.is_empty()) {
		push_text(p_line);
	}
	pending_indent = true;
	print_line(printed);
	printed = "";
}

void TreeDumpVisitor::push_text(const String &p_text) {
	if (pending_indent) {
		printed += indent;
		pending_indent = false;
	}
	printed += p_text;
}

void TreeDumpVisitor::visit_annotation(const AST::AnnotationNode *p_annotation) {
	dump_node(p_annotation);
	increase_indent();
	NodeWalkerVisitor::visit_annotation(p_annotation);
	decrease_indent();
}

void TreeDumpVisitor::visit_array(const AST::ArrayNode *p_array) {
	dump_node(p_array);
	increase_indent();
	NodeWalkerVisitor::visit_array(p_array);
	decrease_indent();
}

void TreeDumpVisitor::visit_assert(const AST::AssertNode *p_assert) {
	dump_node(p_assert);
	increase_indent();
	NodeWalkerVisitor::visit_assert(p_assert);
	decrease_indent();
}
void TreeDumpVisitor::visit_assignable(const AST::AssignableNode *p_assignable) {
	NodeWalkerVisitor::visit_assignable(p_assignable);
}

void TreeDumpVisitor::visit_assignment(const AST::AssignmentNode *p_assignment) {
	dump_node(p_assignment);
	increase_indent();
	NodeWalkerVisitor::visit_assignment(p_assignment);
	decrease_indent();
}

void TreeDumpVisitor::visit_await(const AST::AwaitNode *p_await) {
	dump_node(p_await);
	increase_indent();
	NodeWalkerVisitor::visit_await(p_await);
	decrease_indent();
}

void TreeDumpVisitor::visit_binary_op(const AST::BinaryOpNode *p_binary_op) {
	dump_node(p_binary_op);
	increase_indent();
	NodeWalkerVisitor::visit_binary_op(p_binary_op);
	decrease_indent();
}

void TreeDumpVisitor::visit_break(const AST::BreakNode *p_break) {
	dump_node(p_break);
}

void TreeDumpVisitor::visit_breakpoint(const AST::BreakpointNode *p_breakpoint) {
	dump_node(p_breakpoint);
}

void TreeDumpVisitor::visit_call(const AST::CallNode *p_call) {
	dump_node(p_call);
	increase_indent();
	NodeWalkerVisitor::visit_call(p_call);
	decrease_indent();
}

void TreeDumpVisitor::visit_cast(const AST::CastNode *p_cast) {
	dump_node(p_cast);
	increase_indent();
	NodeWalkerVisitor::visit_cast(p_cast);
	decrease_indent();
}

void TreeDumpVisitor::visit_class(const AST::ClassNode *p_class) {
	dump_node(p_class);
	increase_indent();
	NodeWalkerVisitor::visit_class(p_class);
	decrease_indent();
}

void TreeDumpVisitor::visit_constant(const AST::ConstantNode *p_constant) {
	dump_node(p_constant);
	increase_indent();
	NodeWalkerVisitor::visit_constant(p_constant);
	decrease_indent();
}

void TreeDumpVisitor::visit_continue(const AST::ContinueNode *p_continue) {
	dump_node(p_continue);
}

void TreeDumpVisitor::visit_dictionary(const AST::DictionaryNode *p_dictionary) {
	dump_node(p_dictionary);
	increase_indent();
	NodeWalkerVisitor::visit_dictionary(p_dictionary);
	decrease_indent();
}

void TreeDumpVisitor::visit_enum(const AST::EnumNode *p_enum) {
	dump_node(p_enum);
	increase_indent();
	NodeWalkerVisitor::visit_enum(p_enum);
	decrease_indent();
}

void TreeDumpVisitor::visit_for(const AST::ForNode *p_for) {
	dump_node(p_for);
	increase_indent();
	NodeWalkerVisitor::visit_for(p_for);
	decrease_indent();
}

void TreeDumpVisitor::visit_function(const AST::FunctionNode *p_function) {
	dump_node(p_function);
	increase_indent();
	NodeWalkerVisitor::visit_function(p_function);
	decrease_indent();
}

void TreeDumpVisitor::visit_get_node(const AST::GetNodeNode *p_get_node) {
	dump_node(p_get_node);
	increase_indent();
	NodeWalkerVisitor::visit_get_node(p_get_node);
	decrease_indent();
}

void TreeDumpVisitor::visit_if(const AST::IfNode *p_if) {
	dump_node(p_if);
	increase_indent();
	NodeWalkerVisitor::visit_if(p_if);
	decrease_indent();
}

void TreeDumpVisitor::visit_identifier(const AST::IdentifierNode *p_identifier) {
	dump_node(p_identifier);
}

void TreeDumpVisitor::visit_lambda(const AST::LambdaNode *p_lambda) {
	dump_node(p_lambda);
	increase_indent();
	NodeWalkerVisitor::visit_lambda(p_lambda);
	decrease_indent();
}

void TreeDumpVisitor::visit_literal(const AST::LiteralNode *p_literal) {
	dump_node(p_literal);
}

void TreeDumpVisitor::visit_match(const AST::MatchNode *p_match) {
	dump_node(p_match);
	increase_indent();
	NodeWalkerVisitor::visit_match(p_match);
	decrease_indent();
}

void TreeDumpVisitor::visit_match_branch(const AST::MatchBranchNode *p_match_branch) {
	dump_node(p_match_branch);
	increase_indent();
	NodeWalkerVisitor::visit_match_branch(p_match_branch);
	decrease_indent();
}

void TreeDumpVisitor::visit_parameter(const AST::ParameterNode *p_parameter) {
	dump_node(p_parameter);
	increase_indent();
	NodeWalkerVisitor::visit_parameter(p_parameter);
	decrease_indent();
}

void TreeDumpVisitor::visit_pass(const AST::PassNode *p_pass) {
	dump_node(p_pass);
}

void TreeDumpVisitor::visit_pattern(const AST::PatternNode *p_pattern) {
	dump_node(p_pattern);
	increase_indent();
	NodeWalkerVisitor::visit_pattern(p_pattern);
	decrease_indent();
}

void TreeDumpVisitor::visit_preload(const AST::PreloadNode *p_preload) {
	dump_node(p_preload);
	increase_indent();
	NodeWalkerVisitor::visit_preload(p_preload);
	decrease_indent();
}

void TreeDumpVisitor::visit_return(const AST::ReturnNode *p_return) {
	dump_node(p_return);
	increase_indent();
	NodeWalkerVisitor::visit_return(p_return);
	decrease_indent();
}

void TreeDumpVisitor::visit_self(const AST::SelfNode *p_self) {
	dump_node(p_self);
}

void TreeDumpVisitor::visit_signal(const AST::SignalNode *p_signal) {
	dump_node(p_signal);
	increase_indent();
	NodeWalkerVisitor::visit_signal(p_signal);
	decrease_indent();
}

void TreeDumpVisitor::visit_subscript(const AST::SubscriptNode *p_subscript) {
	dump_node(p_subscript);
	increase_indent();
	NodeWalkerVisitor::visit_subscript(p_subscript);
	decrease_indent();
}

void TreeDumpVisitor::visit_suite(const AST::SuiteNode *p_suite) {
	dump_node(p_suite);
	increase_indent();
	NodeWalkerVisitor::visit_suite(p_suite);
	decrease_indent();
}

void TreeDumpVisitor::visit_ternary_op(const AST::TernaryOpNode *p_ternary_op) {
	dump_node(p_ternary_op);
	increase_indent();
	NodeWalkerVisitor::visit_ternary_op(p_ternary_op);
	decrease_indent();
}

void TreeDumpVisitor::visit_type(const AST::TypeNode *p_type) {
	dump_node(p_type);
	increase_indent();
	NodeWalkerVisitor::visit_type(p_type);
	decrease_indent();
}

void TreeDumpVisitor::visit_type_test(const AST::TypeTestNode *p_type_test) {
	dump_node(p_type_test);
	increase_indent();
	NodeWalkerVisitor::visit_type_test(p_type_test);
	decrease_indent();
}

void TreeDumpVisitor::visit_unary_op(const AST::UnaryOpNode *p_unary_op) {
	dump_node(p_unary_op);
	increase_indent();
	NodeWalkerVisitor::visit_unary_op(p_unary_op);
	decrease_indent();
}

void TreeDumpVisitor::visit_variable(const AST::VariableNode *p_variable) {
	dump_node(p_variable);
	increase_indent();
	NodeWalkerVisitor::visit_variable(p_variable);
	decrease_indent();
}

void TreeDumpVisitor::visit_while(const AST::WhileNode *p_while) {
	dump_node(p_while);
	increase_indent();
	NodeWalkerVisitor::visit_while(p_while);
	decrease_indent();
}
