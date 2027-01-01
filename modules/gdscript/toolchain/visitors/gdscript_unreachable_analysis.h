/**************************************************************************/
/*  gdscript_unreachable_analysis.h                                       */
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

#pragma once

#include "../../gdscript_warning.h"
#include "gdscript_base_visitors.h"

#include "core/string/string_name.h"
#include "core/templates/vector.h"

class UnreachableVisitor : public HierarchicalWalkerConstVisitor {
public:
	struct UnreachableCode {
		StringName function_name;
		StringName unreachable_kind_string;
		GDScriptWarning::Code unreachable_warning = GDScriptWarning::Code::UNREACHABLE_CODE;
		const GDScriptAST::Node *start_node = nullptr;
		const GDScriptAST::Node *end_node = nullptr;
	};

private:
	enum UnreachableKind {
		NONE,
		BREAK,
		CONTINUE,
		RETURN,
		PATTERN,
		UNSATISFIABLE, // for if, for, while conditions
	};

	inline StringName unreachable_kind_as_string(const UnreachableKind p_unreachable_kind) const {
		switch (p_unreachable_kind) {
			case NONE:
				return "none";
			case BREAK:
				return "break";
			case CONTINUE:
				return "continue";
			case RETURN:
				return "return";
			case PATTERN:
				return "pattern";
			case UNSATISFIABLE:
				return "unsatisfiable condition";
			default:
				return "none"; // unreachable
		}
	}

	const StringName AnonymousName = "<anonymous lambda>";
	const StringName DefaultName = "<none>";
	StringName current_function_name = DefaultName;
	bool is_last_pattern = false;
	UnreachableCode current_unreachable;
	Vector<UnreachableCode> unreachable_list;
	UnreachableKind breaking_flow = UnreachableKind::NONE;

	// Helpers
	void node_is_unreachable(const GDScriptAST::Node *p_node);
	void push_current_unreachable();

public:
	Vector<UnreachableCode> get_unreachable_list() { return unreachable_list; }

	// Core logic
	virtual void visit_function(const GDScriptAST::FunctionNode *p_function) override;
	virtual void visit_suite(const GDScriptAST::SuiteNode *p_suite) override;
	virtual void visit_statement(const GDScriptAST::Node *p_statement) override;

	// Simple Unreachable trigger
	virtual void visit_break(const GDScriptAST::BreakNode *p_break) override;
	virtual void visit_continue(const GDScriptAST::ContinueNode *p_continue) override;
	virtual void visit_return(const GDScriptAST::ReturnNode *p_return) override;

	// Constructs specific triggers
	virtual void visit_match(const GDScriptAST::MatchNode *p_match) override;
	virtual void visit_match_branch(const GDScriptAST::MatchBranchNode *p_match_branch) override;
	virtual void visit_if(const GDScriptAST::IfNode *p_if) override;
	virtual void visit_for(const GDScriptAST::ForNode *p_for) override;
	virtual void visit_while(const GDScriptAST::WhileNode *p_while) override;
};
