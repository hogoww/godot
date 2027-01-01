/**************************************************************************/
/*  gdscript_base_visitors.h                                              */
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
#include "gdscript_ast_walker.h"

// Defines the API.
// Default behavior is to do nothing.
class BaseConstVisitor {
public:
	// Keep in sync with non const !
	// Node visits
	virtual void visit_annotation(const GDScriptAST::AnnotationNode *p_annotation) {}
	virtual void visit_array(const GDScriptAST::ArrayNode *p_array) {}
	virtual void visit_assert(const GDScriptAST::AssertNode *p_assert) {}
	virtual void visit_assignable(const GDScriptAST::AssignableNode *p_assignable) {}
	virtual void visit_assignment(const GDScriptAST::AssignmentNode *p_assignment) {}
	virtual void visit_await(const GDScriptAST::AwaitNode *p_await) {}
	virtual void visit_binary_op(const GDScriptAST::BinaryOpNode *p_binary_op) {}
	virtual void visit_break(const GDScriptAST::BreakNode *p_break) {}
	virtual void visit_breakpoint(const GDScriptAST::BreakpointNode *p_breakpoint) {}
	virtual void visit_call(const GDScriptAST::CallNode *p_call) {}
	virtual void visit_cast(const GDScriptAST::CastNode *p_cast) {}
	virtual void visit_class(const GDScriptAST::ClassNode *p_class) {}
	virtual void visit_constant(const GDScriptAST::ConstantNode *p_constant) {}
	virtual void visit_continue(const GDScriptAST::ContinueNode *p_continue) {}
	virtual void visit_dictionary(const GDScriptAST::DictionaryNode *p_dictionary) {}
	virtual void visit_expression(const GDScriptAST::ExpressionNode *p_expression) {}
	virtual void visit_enum(const GDScriptAST::EnumNode *p_enum) {}
	virtual void visit_for(const GDScriptAST::ForNode *p_for) {}
	virtual void visit_function(const GDScriptAST::FunctionNode *p_function) {}
	virtual void visit_get_node(const GDScriptAST::GetNodeNode *p_get_node) {}
	virtual void visit_if(const GDScriptAST::IfNode *p_if) {}
	virtual void visit_identifier(const GDScriptAST::IdentifierNode *p_identifier) {}
	virtual void visit_lambda(const GDScriptAST::LambdaNode *p_lambda) {}
	virtual void visit_literal(const GDScriptAST::LiteralNode *p_literal) {}
	virtual void visit_match(const GDScriptAST::MatchNode *p_match) {}
	virtual void visit_match_branch(const GDScriptAST::MatchBranchNode *p_match_branch) {}
	virtual void visit_node(const GDScriptAST::Node *p_node) {}
	virtual void visit_parameter(const GDScriptAST::ParameterNode *p_parameter) {}
	virtual void visit_pass(const GDScriptAST::PassNode *p_pass) {}
	virtual void visit_pattern(const GDScriptAST::PatternNode *p_pattern) {}
	virtual void visit_preload(const GDScriptAST::PreloadNode *p_preload) {}
	virtual void visit_return(const GDScriptAST::ReturnNode *p_return) {}
	virtual void visit_self(const GDScriptAST::SelfNode *p_self) {}
	virtual void visit_signal(const GDScriptAST::SignalNode *p_signal) {}
	virtual void visit_subscript(const GDScriptAST::SubscriptNode *p_subscript) {}
	virtual void visit_suite(const GDScriptAST::SuiteNode *p_suite) {}
	virtual void visit_ternary_op(const GDScriptAST::TernaryOpNode *p_ternary_op) {}
	virtual void visit_type(const GDScriptAST::TypeNode *p_type) {}
	virtual void visit_type_test(const GDScriptAST::TypeTestNode *p_type_test) {}
	virtual void visit_unary_op(const GDScriptAST::UnaryOpNode *p_unary_op) {}
	virtual void visit_variable(const GDScriptAST::VariableNode *p_variable) {}
	virtual void visit_while(const GDScriptAST::WhileNode *p_while) {}

	// Although not strickly a node, it's interesting to have an entry point on statements & members.
	virtual void visit_statement(const GDScriptAST::Node *p_statement) {}
	virtual void visit_member(const GDScriptAST::ClassNode::Member *p_member) {}

	// visitors entry point.
	virtual void visit_tree(const GDScriptAST::Node *p_node);

	BaseConstVisitor() {}
	virtual ~BaseConstVisitor() {}
	BaseConstVisitor(const BaseConstVisitor &) = delete;
	BaseConstVisitor &operator=(const BaseConstVisitor &) = delete;
};

class BaseVisitor {
public:
	// Keep in sync with const !
	// Node visits
	virtual void visit_annotation(GDScriptAST::AnnotationNode *p_annotation) {}
	virtual void visit_array(GDScriptAST::ArrayNode *p_array) {}
	virtual void visit_assert(GDScriptAST::AssertNode *p_assert) {}
	virtual void visit_assignable(GDScriptAST::AssignableNode *p_assignable) {}
	virtual void visit_assignment(GDScriptAST::AssignmentNode *p_assignment) {}
	virtual void visit_await(GDScriptAST::AwaitNode *p_await) {}
	virtual void visit_binary_op(GDScriptAST::BinaryOpNode *p_binary_op) {}
	virtual void visit_break(GDScriptAST::BreakNode *p_break) {}
	virtual void visit_breakpoint(GDScriptAST::BreakpointNode *p_breakpoint) {}
	virtual void visit_call(GDScriptAST::CallNode *p_call) {}
	virtual void visit_cast(GDScriptAST::CastNode *p_cast) {}
	virtual void visit_class(GDScriptAST::ClassNode *p_class) {}
	virtual void visit_constant(GDScriptAST::ConstantNode *p_constant) {}
	virtual void visit_continue(GDScriptAST::ContinueNode *p_continue) {}
	virtual void visit_dictionary(GDScriptAST::DictionaryNode *p_dictionary) {}
	virtual void visit_expression(GDScriptAST::ExpressionNode *p_expression) {}
	virtual void visit_enum(GDScriptAST::EnumNode *p_enum) {}
	virtual void visit_for(GDScriptAST::ForNode *p_for) {}
	virtual void visit_function(GDScriptAST::FunctionNode *p_function) {}
	virtual void visit_get_node(GDScriptAST::GetNodeNode *p_get_node) {}
	virtual void visit_if(GDScriptAST::IfNode *p_if) {}
	virtual void visit_identifier(GDScriptAST::IdentifierNode *p_identifier) {}
	virtual void visit_lambda(GDScriptAST::LambdaNode *p_lambda) {}
	virtual void visit_literal(GDScriptAST::LiteralNode *p_literal) {}
	virtual void visit_match(GDScriptAST::MatchNode *p_match) {}
	virtual void visit_match_branch(GDScriptAST::MatchBranchNode *p_match_branch) {}
	virtual void visit_node(GDScriptAST::Node *p_node) {}
	virtual void visit_parameter(GDScriptAST::ParameterNode *p_parameter) {}
	virtual void visit_pass(GDScriptAST::PassNode *p_pass) {}
	virtual void visit_pattern(GDScriptAST::PatternNode *p_pattern) {}
	virtual void visit_preload(GDScriptAST::PreloadNode *p_preload) {}
	virtual void visit_return(GDScriptAST::ReturnNode *p_return) {}
	virtual void visit_self(GDScriptAST::SelfNode *p_self) {}
	virtual void visit_signal(GDScriptAST::SignalNode *p_signal) {}
	virtual void visit_subscript(GDScriptAST::SubscriptNode *p_subscript) {}
	virtual void visit_suite(GDScriptAST::SuiteNode *p_suite) {}
	virtual void visit_ternary_op(GDScriptAST::TernaryOpNode *p_ternary_op) {}
	virtual void visit_type(GDScriptAST::TypeNode *p_type) {}
	virtual void visit_type_test(GDScriptAST::TypeTestNode *p_type_test) {}
	virtual void visit_unary_op(GDScriptAST::UnaryOpNode *p_unary_op) {}
	virtual void visit_variable(GDScriptAST::VariableNode *p_variable) {}
	virtual void visit_while(GDScriptAST::WhileNode *p_while) {}

	// Although not strickly a node, it's interesting to have an entry point on statements & members.
	virtual void visit_statement(GDScriptAST::Node *p_statement) {}
	virtual void visit_member(GDScriptAST::ClassNode::Member *p_member) {}

	// visitors entry point.
	virtual void visit_tree(GDScriptAST::Node *p_node);

	BaseVisitor() {}
	virtual ~BaseVisitor() {}
	BaseVisitor(const BaseVisitor &) = delete;
	BaseVisitor &operator=(const BaseVisitor &) = delete;
};

// Basic walking scheme, in 2 parts.
// 1/ Every node climbs its inheritance tree.
// e.g., For a ReturnNode will call `visit_return`, then 'visit_node'.
// 2/ When it reaches `visit_node`, it will visit the children of that node.
// e.g., For a ReturnNode will visit its ReturnValue::ExpressionNode.

// Keep in sync with non const version !
class HierarchicalWalkerConstVisitor : public BaseConstVisitor {
protected:
	ASTConstWalker walker;

public:
	HierarchicalWalkerConstVisitor() { walker.visitor = this; }
	virtual ~HierarchicalWalkerConstVisitor() {}

	// When the override list is long, leave the full list, and comment out what's unused.
	virtual void visit_annotation(const GDScriptAST::AnnotationNode *p_annotation) override;
	virtual void visit_array(const GDScriptAST::ArrayNode *p_array) override;
	virtual void visit_assert(const GDScriptAST::AssertNode *p_assert) override;
	// virtual void visit_assignable(const GDScriptAST::AssignableNode *p_assignable) override;
	virtual void visit_assignment(const GDScriptAST::AssignmentNode *p_assignment) override;
	virtual void visit_await(const GDScriptAST::AwaitNode *p_await) override;
	virtual void visit_binary_op(const GDScriptAST::BinaryOpNode *p_binary_op) override;
	virtual void visit_break(const GDScriptAST::BreakNode *p_break) override;
	virtual void visit_breakpoint(const GDScriptAST::BreakpointNode *p_breakpoint) override;
	virtual void visit_constant(const GDScriptAST::ConstantNode *p_constant) override;
	virtual void visit_continue(const GDScriptAST::ContinueNode *p_continue) override;
	virtual void visit_call(const GDScriptAST::CallNode *p_call) override;
	virtual void visit_cast(const GDScriptAST::CastNode *p_cast) override;
	virtual void visit_class(const GDScriptAST::ClassNode *p_class) override;
	virtual void visit_dictionary(const GDScriptAST::DictionaryNode *p_dictionary) override;
	virtual void visit_enum(const GDScriptAST::EnumNode *p_enum) override;
	// virtual void visit_expression(const GDScriptAST::ExpressionNode *p_expression) override;
	virtual void visit_for(const GDScriptAST::ForNode *p_for) override;
	virtual void visit_function(const GDScriptAST::FunctionNode *p_function) override;
	virtual void visit_get_node(const GDScriptAST::GetNodeNode *p_get_node) override;
	virtual void visit_identifier(const GDScriptAST::IdentifierNode *p_identifier) override;
	virtual void visit_if(const GDScriptAST::IfNode *p_if) override;
	virtual void visit_lambda(const GDScriptAST::LambdaNode *p_lambda) override;
	virtual void visit_literal(const GDScriptAST::LiteralNode *p_literal) override;
	virtual void visit_match(const GDScriptAST::MatchNode *p_match) override;
	virtual void visit_match_branch(const GDScriptAST::MatchBranchNode *p_match_branch) override;
	virtual void visit_node(const GDScriptAST::Node *p_node) override;
	virtual void visit_parameter(const GDScriptAST::ParameterNode *p_parameter) override;
	virtual void visit_pattern(const GDScriptAST::PatternNode *p_pattern) override;
	virtual void visit_pass(const GDScriptAST::PassNode *p_pass) override;
	virtual void visit_preload(const GDScriptAST::PreloadNode *p_preload) override;
	virtual void visit_return(const GDScriptAST::ReturnNode *p_return) override;
	virtual void visit_self(const GDScriptAST::SelfNode *p_self) override;
	virtual void visit_signal(const GDScriptAST::SignalNode *p_signal) override;
	virtual void visit_subscript(const GDScriptAST::SubscriptNode *p_subscript) override;
	virtual void visit_suite(const GDScriptAST::SuiteNode *p_suite) override;
	virtual void visit_ternary_op(const GDScriptAST::TernaryOpNode *p_ternary_op) override;
	virtual void visit_type(const GDScriptAST::TypeNode *p_type) override;
	virtual void visit_type_test(const GDScriptAST::TypeTestNode *p_type_test) override;
	virtual void visit_unary_op(const GDScriptAST::UnaryOpNode *p_unary_op) override;
	virtual void visit_variable(const GDScriptAST::VariableNode *p_variable) override;
	virtual void visit_while(const GDScriptAST::WhileNode *p_while) override;

	// Non node api.
	virtual void visit_statement(const GDScriptAST::Node *p_statement) override;
	virtual void visit_member(const GDScriptAST::ClassNode::Member *p_member) override;
};

// Keep in sync with const version !
class HierarchicalWalkerVisitor : public BaseVisitor {
protected:
	ASTWalker walker;

public:
	HierarchicalWalkerVisitor() { walker.visitor = this; }
	virtual ~HierarchicalWalkerVisitor() {}

	// When the override list is long, leave the full list, and comment out what's unused.
	virtual void visit_annotation(GDScriptAST::AnnotationNode *p_annotation) override;
	virtual void visit_array(GDScriptAST::ArrayNode *p_array) override;
	virtual void visit_assert(GDScriptAST::AssertNode *p_assert) override;
	// virtual void visit_assignable(GDScriptAST::AssignableNode *p_assignable) override;
	virtual void visit_assignment(GDScriptAST::AssignmentNode *p_assignment) override;
	virtual void visit_await(GDScriptAST::AwaitNode *p_await) override;
	virtual void visit_binary_op(GDScriptAST::BinaryOpNode *p_binary_op) override;
	virtual void visit_break(GDScriptAST::BreakNode *p_break) override;
	virtual void visit_breakpoint(GDScriptAST::BreakpointNode *p_breakpoint) override;
	virtual void visit_constant(GDScriptAST::ConstantNode *p_constant) override;
	virtual void visit_continue(GDScriptAST::ContinueNode *p_continue) override;
	virtual void visit_call(GDScriptAST::CallNode *p_call) override;
	virtual void visit_cast(GDScriptAST::CastNode *p_cast) override;
	virtual void visit_class(GDScriptAST::ClassNode *p_class) override;
	virtual void visit_dictionary(GDScriptAST::DictionaryNode *p_dictionary) override;
	virtual void visit_enum(GDScriptAST::EnumNode *p_enum) override;
	// virtual void visit_expression(GDScriptAST::ExpressionNode *p_expression) override;
	virtual void visit_for(GDScriptAST::ForNode *p_for) override;
	virtual void visit_function(GDScriptAST::FunctionNode *p_function) override;
	virtual void visit_get_node(GDScriptAST::GetNodeNode *p_get_node) override;
	virtual void visit_identifier(GDScriptAST::IdentifierNode *p_identifier) override;
	virtual void visit_if(GDScriptAST::IfNode *p_if) override;
	virtual void visit_lambda(GDScriptAST::LambdaNode *p_lambda) override;
	virtual void visit_literal(GDScriptAST::LiteralNode *p_literal) override;
	virtual void visit_match(GDScriptAST::MatchNode *p_match) override;
	virtual void visit_match_branch(GDScriptAST::MatchBranchNode *p_match_branch) override;
	virtual void visit_node(GDScriptAST::Node *p_node) override;
	virtual void visit_parameter(GDScriptAST::ParameterNode *p_parameter) override;
	virtual void visit_pattern(GDScriptAST::PatternNode *p_pattern) override;
	virtual void visit_pass(GDScriptAST::PassNode *p_pass) override;
	virtual void visit_preload(GDScriptAST::PreloadNode *p_preload) override;
	virtual void visit_return(GDScriptAST::ReturnNode *p_return) override;
	virtual void visit_self(GDScriptAST::SelfNode *p_self) override;
	virtual void visit_signal(GDScriptAST::SignalNode *p_signal) override;
	virtual void visit_subscript(GDScriptAST::SubscriptNode *p_subscript) override;
	virtual void visit_suite(GDScriptAST::SuiteNode *p_suite) override;
	virtual void visit_ternary_op(GDScriptAST::TernaryOpNode *p_ternary_op) override;
	virtual void visit_type(GDScriptAST::TypeNode *p_type) override;
	virtual void visit_type_test(GDScriptAST::TypeTestNode *p_type_test) override;
	virtual void visit_unary_op(GDScriptAST::UnaryOpNode *p_unary_op) override;
	virtual void visit_variable(GDScriptAST::VariableNode *p_variable) override;
	virtual void visit_while(GDScriptAST::WhileNode *p_while) override;

	// Non node api.
	virtual void visit_statement(GDScriptAST::Node *p_statement) override;
	virtual void visit_member(GDScriptAST::ClassNode::Member *p_member) override;
};
