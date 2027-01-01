/**************************************************************************/
/*  gdscript_ast_walker.h                                                 */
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

#include "../gdscript_ast.h"

class BaseConstVisitor;
class BaseVisitor;

// These Walkers provides a simple API to walk nodes children and their subclasses to visitors.
// They have needless nullptr checks for a fully parsed AST.
// This is because, these Walkers are expected to work on partial ASTs, e.g., in error cases.

// Keep in sync with non-const version !
struct ASTConstWalker {
	ASTConstWalker() {}
	ASTConstWalker(const ASTConstWalker &) = delete;
	ASTConstWalker &operator=(const ASTConstWalker &) = delete;

	BaseConstVisitor *visitor;

	// Children walking for every node with children.
	void walk_annotation_children(const GDScriptAST::AnnotationNode *p_annotation);
	void walk_array_children(const GDScriptAST::ArrayNode *p_array);
	void walk_assert_children(const GDScriptAST::AssertNode *p_assert);
	void walk_assignment_children(const GDScriptAST::AssignmentNode *p_assignment);
	void walk_await_children(const GDScriptAST::AwaitNode *p_await);
	void walk_binary_op_children(const GDScriptAST::BinaryOpNode *p_binary_op);
	// void walk_break_children(const GDScriptAST::BreakNode *p_break);
	// void walk_breakpoint_children(const GDScriptAST::BreakpointNode *p_breakpoint);
	// void walk_constant_children(const GDScriptAST::ConstantNode *p_constant);
	// void walk_continue_children(const GDScriptAST::ContinueNode *p_continue);
	void walk_call_children(const GDScriptAST::CallNode *p_call);
	void walk_cast_children(const GDScriptAST::CastNode *p_cast);
	void walk_class_children(const GDScriptAST::ClassNode *p_class);
	void walk_dictionary_children(const GDScriptAST::DictionaryNode *p_dictionary);
	void walk_enum_children(const GDScriptAST::EnumNode *p_enum);
	// void walk_expression_children(const GDScriptAST::ExpressionNode *p_expression);
	void walk_for_children(const GDScriptAST::ForNode *p_for);
	void walk_function_children(const GDScriptAST::FunctionNode *p_function);
	// void walk_get_node_children(const GDScriptAST::GetNodeNode *p_get_node);
	// void walk_identifier_children(const GDScriptAST::IdentifierNode *p_identifier);
	void walk_if_children(const GDScriptAST::IfNode *p_if);
	void walk_lambda_children(const GDScriptAST::LambdaNode *p_lambda);
	// void walk_literal_children(const GDScriptAST::LiteralNode *p_literal);
	void walk_match_children(const GDScriptAST::MatchNode *p_match);
	void walk_match_branch_children(const GDScriptAST::MatchBranchNode *p_match_branch);
	// void walk_node_children(const GDScriptAST::Node *p_node);
	// void walk_parameter_children(const GDScriptAST::ParameterNode *p_parameter);
	void walk_pattern_children(const GDScriptAST::PatternNode *p_pattern);
	// void walk_pass_children(const GDScriptAST::PassNode *p_pass);
	void walk_preload_children(const GDScriptAST::PreloadNode *p_preload);
	void walk_return_children(const GDScriptAST::ReturnNode *p_return);
	// void walk_self_children(const GDScriptAST::SelfNode *p_self);
	void walk_signal_children(const GDScriptAST::SignalNode *p_signal);
	void walk_subscript_children(const GDScriptAST::SubscriptNode *p_subscript);
	void walk_suite_children(const GDScriptAST::SuiteNode *p_suite);
	void walk_ternary_op_children(const GDScriptAST::TernaryOpNode *p_ternary_op);
	void walk_type_children(const GDScriptAST::TypeNode *p_type);
	void walk_type_test_children(const GDScriptAST::TypeTestNode *p_type_test);
	void walk_unary_op_children(const GDScriptAST::UnaryOpNode *p_unary_op);
	void walk_variable_children(const GDScriptAST::VariableNode *p_variable);
	void walk_while_children(const GDScriptAST::WhileNode *p_while);

	// Superclasses with children.
	void walk_assignable_children(const GDScriptAST::AssignableNode *p_assignable);

	// Non node API.
	void walk_statement(const GDScriptAST::Node *p_statement);
	void walk_class_member(const GDScriptAST::ClassNode::Member *p_member);

	// Dynamic dispatch to walk_X_children.
	void walk_children(const GDScriptAST::Node *p_node);

	// Climb to superclasses.
	void climb_to_assignable(const GDScriptAST::AssignableNode *p_assignable);
	void climb_to_expression(const GDScriptAST::ExpressionNode *p_expression);
	void climb_to_node(const GDScriptAST::Node *p_node);

	// Nodes climb to their superclasses, use this to start climbing.
	// Relies on C++ method lookup.
	void climb_inheritance(const GDScriptAST::AssignableNode *p_assignable);
	void climb_inheritance(const GDScriptAST::ExpressionNode *p_expression);
	void climb_inheritance(const GDScriptAST::Node *p_node);
}; // ASTConstWalker

// Keep in sync with const version !
struct ASTWalker {
	ASTWalker() {}
	ASTWalker(const ASTWalker &) = delete;
	ASTWalker &operator=(const ASTWalker &) = delete;

	BaseVisitor *visitor;

	// Children walking for every node with children.
	void walk_annotation_children(GDScriptAST::AnnotationNode *p_annotation);
	void walk_array_children(GDScriptAST::ArrayNode *p_array);
	void walk_assert_children(GDScriptAST::AssertNode *p_assert);
	void walk_assignment_children(GDScriptAST::AssignmentNode *p_assignment);
	void walk_await_children(GDScriptAST::AwaitNode *p_await);
	void walk_binary_op_children(GDScriptAST::BinaryOpNode *p_binary_op);
	// void walk_break_children(GDScriptAST::BreakNode *p_break);
	// void walk_breakpoint_children(GDScriptAST::BreakpointNode *p_breakpoint);
	// void walk_constant_children(GDScriptAST::ConstantNode *p_constant);
	// void walk_continue_children(GDScriptAST::ContinueNode *p_continue);
	void walk_call_children(GDScriptAST::CallNode *p_call);
	void walk_cast_children(GDScriptAST::CastNode *p_cast);
	void walk_class_children(GDScriptAST::ClassNode *p_class);
	void walk_dictionary_children(GDScriptAST::DictionaryNode *p_dictionary);
	void walk_enum_children(GDScriptAST::EnumNode *p_enum);
	// void walk_expression_children(GDScriptAST::ExpressionNode *p_expression);
	void walk_for_children(GDScriptAST::ForNode *p_for);
	void walk_function_children(GDScriptAST::FunctionNode *p_function);
	// void walk_get_node_children(GDScriptAST::GetNodeNode *p_get_node);
	// void walk_identifier_children(GDScriptAST::IdentifierNode *p_identifier);
	void walk_if_children(GDScriptAST::IfNode *p_if);
	void walk_lambda_children(GDScriptAST::LambdaNode *p_lambda);
	// void walk_literal_children(GDScriptAST::LiteralNode *p_literal);
	void walk_match_children(GDScriptAST::MatchNode *p_match);
	void walk_match_branch_children(GDScriptAST::MatchBranchNode *p_match_branch);
	// void walk_node_children(GDScriptAST::Node *p_node);
	// void walk_parameter_children(GDScriptAST::ParameterNode *p_parameter);
	void walk_pattern_children(GDScriptAST::PatternNode *p_pattern);
	// void walk_pass_children(GDScriptAST::PassNode *p_pass);
	void walk_preload_children(GDScriptAST::PreloadNode *p_preload);
	void walk_return_children(GDScriptAST::ReturnNode *p_return);
	// void walk_self_children(GDScriptAST::SelfNode *p_self);
	void walk_signal_children(GDScriptAST::SignalNode *p_signal);
	void walk_subscript_children(GDScriptAST::SubscriptNode *p_subscript);
	void walk_suite_children(GDScriptAST::SuiteNode *p_suite);
	void walk_ternary_op_children(GDScriptAST::TernaryOpNode *p_ternary_op);
	void walk_type_children(GDScriptAST::TypeNode *p_type);
	void walk_type_test_children(GDScriptAST::TypeTestNode *p_type_test);
	void walk_unary_op_children(GDScriptAST::UnaryOpNode *p_unary_op);
	void walk_variable_children(GDScriptAST::VariableNode *p_variable);
	void walk_while_children(GDScriptAST::WhileNode *p_while);

	// Superclasses with children.
	void walk_assignable_children(GDScriptAST::AssignableNode *p_assignable);

	// Non node API.
	void walk_statement(GDScriptAST::Node *p_statement);
	void walk_class_member(GDScriptAST::ClassNode::Member *p_member);

	// Dynamic dispatch to walk_X_children.
	void walk_children(GDScriptAST::Node *p_node);

	// Climb to superclasses.
	void climb_to_assignable(GDScriptAST::AssignableNode *p_assignable);
	void climb_to_expression(GDScriptAST::ExpressionNode *p_expression);
	void climb_to_node(GDScriptAST::Node *p_node);

	// Nodes climb to their superclasses, use this to start climbing.
	// Relies on C++ method lookup.
	void climb_inheritance(GDScriptAST::AssignableNode *p_assignable);
	void climb_inheritance(GDScriptAST::ExpressionNode *p_expression);
	void climb_inheritance(GDScriptAST::Node *p_node);
}; // ASTWalker
