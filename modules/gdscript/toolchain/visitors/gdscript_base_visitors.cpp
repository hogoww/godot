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

void BaseConstVisitor::visit_tree(const AST::Node *p_node) {
	p_node->accept_visitor(this);
}

void HierarchicalWalkerConstVisitor::visit_node(const AST::Node *p_node) {
	walker.walk_children(p_node);
}

// [Start] Every *following* `visit` only calls `climb_inheritance`.
void HierarchicalWalkerConstVisitor::visit_annotation(const AST::AnnotationNode *p_annotation) {
	walker.climb_inheritance(p_annotation);
}
void HierarchicalWalkerConstVisitor::visit_array(const AST::ArrayNode *p_array) {
	walker.climb_inheritance(p_array);
}
void HierarchicalWalkerConstVisitor::visit_assert(const AST::AssertNode *p_assert) {
	walker.climb_inheritance(p_assert);
}
void HierarchicalWalkerConstVisitor::visit_assignment(const AST::AssignmentNode *p_assignment) {
	walker.climb_inheritance(p_assignment);
}
void HierarchicalWalkerConstVisitor::visit_await(const AST::AwaitNode *p_await) {
	walker.climb_inheritance(p_await);
}
void HierarchicalWalkerConstVisitor::visit_binary_op(const AST::BinaryOpNode *p_binary_op) {
	walker.climb_inheritance(p_binary_op);
}
void HierarchicalWalkerConstVisitor::visit_call(const AST::CallNode *p_call) {
	walker.climb_inheritance(p_call);
}
void HierarchicalWalkerConstVisitor::visit_cast(const AST::CastNode *p_cast) {
	walker.climb_inheritance(p_cast);
}
void HierarchicalWalkerConstVisitor::visit_break(const AST::BreakNode *p_break) {
	walker.climb_inheritance(p_break);
}
void HierarchicalWalkerConstVisitor::visit_breakpoint(const AST::BreakpointNode *p_breakpoint) {
	walker.climb_inheritance(p_breakpoint);
}
void HierarchicalWalkerConstVisitor::visit_class(const AST::ClassNode *p_class) {
	walker.climb_inheritance(p_class);
}
void HierarchicalWalkerConstVisitor::visit_constant(const AST::ConstantNode *p_constant) {
	walker.climb_inheritance(p_constant);
}
void HierarchicalWalkerConstVisitor::visit_continue(const AST::ContinueNode *p_continue) {
	walker.climb_inheritance(p_continue);
}
void HierarchicalWalkerConstVisitor::visit_dictionary(const AST::DictionaryNode *p_dictionary) {
	walker.climb_inheritance(p_dictionary);
}
void HierarchicalWalkerConstVisitor::visit_enum(const AST::EnumNode *p_enum) {
	walker.climb_inheritance(p_enum);
}
void HierarchicalWalkerConstVisitor::visit_for(const AST::ForNode *p_for) {
	walker.climb_inheritance(p_for);
}
void HierarchicalWalkerConstVisitor::visit_function(const AST::FunctionNode *p_function) {
	walker.climb_inheritance(p_function);
}
void HierarchicalWalkerConstVisitor::visit_get_node(const AST::GetNodeNode *p_get_node) {
	walker.climb_inheritance(p_get_node);
}
void HierarchicalWalkerConstVisitor::visit_if(const AST::IfNode *p_if) {
	walker.climb_inheritance(p_if);
}
void HierarchicalWalkerConstVisitor::visit_identifier(const AST::IdentifierNode *p_identifier) {
	walker.climb_inheritance(p_identifier);
}
void HierarchicalWalkerConstVisitor::visit_lambda(const AST::LambdaNode *p_lambda) {
	walker.climb_inheritance(p_lambda);
}
void HierarchicalWalkerConstVisitor::visit_match(const AST::MatchNode *p_match) {
	walker.climb_inheritance(p_match);
}
void HierarchicalWalkerConstVisitor::visit_literal(const AST::LiteralNode *p_literal) {
	walker.climb_inheritance(p_literal);
}
void HierarchicalWalkerConstVisitor::visit_match_branch(const AST::MatchBranchNode *p_match_branch) {
	walker.climb_inheritance(p_match_branch);
}
void HierarchicalWalkerConstVisitor::visit_parameter(const AST::ParameterNode *p_parameter) {
	walker.climb_inheritance(p_parameter);
}
void HierarchicalWalkerConstVisitor::visit_pass(const AST::PassNode *p_pass) {
	walker.climb_inheritance(p_pass);
}
void HierarchicalWalkerConstVisitor::visit_pattern(const AST::PatternNode *p_pattern) {
	walker.climb_inheritance(p_pattern);
}
void HierarchicalWalkerConstVisitor::visit_preload(const AST::PreloadNode *p_preload) {
	walker.climb_inheritance(p_preload);
}
void HierarchicalWalkerConstVisitor::visit_return(const AST::ReturnNode *p_return) {
	walker.climb_inheritance(p_return);
}
void HierarchicalWalkerConstVisitor::visit_self(const AST::SelfNode *p_self) {
	walker.climb_inheritance(p_self);
}
void HierarchicalWalkerConstVisitor::visit_signal(const AST::SignalNode *p_signal) {
	walker.climb_inheritance(p_signal);
}
void HierarchicalWalkerConstVisitor::visit_subscript(const AST::SubscriptNode *p_subscript) {
	walker.climb_inheritance(p_subscript);
}
void HierarchicalWalkerConstVisitor::visit_suite(const AST::SuiteNode *p_suite) {
	walker.climb_inheritance(p_suite);
}
void HierarchicalWalkerConstVisitor::visit_ternary_op(const AST::TernaryOpNode *p_ternary_op) {
	walker.climb_inheritance(p_ternary_op);
}
void HierarchicalWalkerConstVisitor::visit_type(const AST::TypeNode *p_type) {
	walker.climb_inheritance(p_type);
}
void HierarchicalWalkerConstVisitor::visit_type_test(const AST::TypeTestNode *p_type_test) {
	walker.climb_inheritance(p_type_test);
}
void HierarchicalWalkerConstVisitor::visit_unary_op(const AST::UnaryOpNode *p_unary_op) {
	walker.climb_inheritance(p_unary_op);
}
void HierarchicalWalkerConstVisitor::visit_variable(const AST::VariableNode *p_variable) {
	walker.climb_inheritance(p_variable);
}
void HierarchicalWalkerConstVisitor::visit_while(const AST::WhileNode *p_while) {
	walker.climb_inheritance(p_while);
}
// [End] Every *previous* `visit` only calls `climb_inheritance`.

// Non node API.
void HierarchicalWalkerConstVisitor::visit_member(const AST::ClassNode::Member *p_member) {
	walker.walk_class_member(p_member);
}

void HierarchicalWalkerConstVisitor::visit_statement(const AST::Node *p_node) {
	walker.walk_statement(p_node);
}

// ###############################################################

void BaseVisitor::visit_tree(AST::Node *p_node) {
	p_node->accept_visitor(this);
}

void HierarchicalWalkerVisitor::visit_node(AST::Node *p_node) {
	walker.walk_children(p_node);
}

// [Start] Every *following* `visit` only calls `climb_inheritance`.
void HierarchicalWalkerVisitor::visit_annotation(AST::AnnotationNode *p_annotation) {
	walker.climb_inheritance(p_annotation);
}
void HierarchicalWalkerVisitor::visit_array(AST::ArrayNode *p_array) {
	walker.climb_inheritance(p_array);
}
void HierarchicalWalkerVisitor::visit_assert(AST::AssertNode *p_assert) {
	walker.climb_inheritance(p_assert);
}
void HierarchicalWalkerVisitor::visit_assignment(AST::AssignmentNode *p_assignment) {
	walker.climb_inheritance(p_assignment);
}
void HierarchicalWalkerVisitor::visit_await(AST::AwaitNode *p_await) {
	walker.climb_inheritance(p_await);
}
void HierarchicalWalkerVisitor::visit_binary_op(AST::BinaryOpNode *p_binary_op) {
	walker.climb_inheritance(p_binary_op);
}
void HierarchicalWalkerVisitor::visit_call(AST::CallNode *p_call) {
	walker.climb_inheritance(p_call);
}
void HierarchicalWalkerVisitor::visit_cast(AST::CastNode *p_cast) {
	walker.climb_inheritance(p_cast);
}
void HierarchicalWalkerVisitor::visit_break(AST::BreakNode *p_break) {
	walker.climb_inheritance(p_break);
}
void HierarchicalWalkerVisitor::visit_breakpoint(AST::BreakpointNode *p_breakpoint) {
	walker.climb_inheritance(p_breakpoint);
}
void HierarchicalWalkerVisitor::visit_class(AST::ClassNode *p_class) {
	walker.climb_inheritance(p_class);
}
void HierarchicalWalkerVisitor::visit_constant(AST::ConstantNode *p_constant) {
	walker.climb_inheritance(p_constant);
}
void HierarchicalWalkerVisitor::visit_continue(AST::ContinueNode *p_continue) {
	walker.climb_inheritance(p_continue);
}
void HierarchicalWalkerVisitor::visit_dictionary(AST::DictionaryNode *p_dictionary) {
	walker.climb_inheritance(p_dictionary);
}
void HierarchicalWalkerVisitor::visit_enum(AST::EnumNode *p_enum) {
	walker.climb_inheritance(p_enum);
}
void HierarchicalWalkerVisitor::visit_for(AST::ForNode *p_for) {
	walker.climb_inheritance(p_for);
}
void HierarchicalWalkerVisitor::visit_function(AST::FunctionNode *p_function) {
	walker.climb_inheritance(p_function);
}
void HierarchicalWalkerVisitor::visit_get_node(AST::GetNodeNode *p_get_node) {
	walker.climb_inheritance(p_get_node);
}
void HierarchicalWalkerVisitor::visit_if(AST::IfNode *p_if) {
	walker.climb_inheritance(p_if);
}
void HierarchicalWalkerVisitor::visit_identifier(AST::IdentifierNode *p_identifier) {
	walker.climb_inheritance(p_identifier);
}
void HierarchicalWalkerVisitor::visit_lambda(AST::LambdaNode *p_lambda) {
	walker.climb_inheritance(p_lambda);
}
void HierarchicalWalkerVisitor::visit_match(AST::MatchNode *p_match) {
	walker.climb_inheritance(p_match);
}
void HierarchicalWalkerVisitor::visit_literal(AST::LiteralNode *p_literal) {
	walker.climb_inheritance(p_literal);
}
void HierarchicalWalkerVisitor::visit_match_branch(AST::MatchBranchNode *p_match_branch) {
	walker.climb_inheritance(p_match_branch);
}
void HierarchicalWalkerVisitor::visit_parameter(AST::ParameterNode *p_parameter) {
	walker.climb_inheritance(p_parameter);
}
void HierarchicalWalkerVisitor::visit_pass(AST::PassNode *p_pass) {
	walker.climb_inheritance(p_pass);
}
void HierarchicalWalkerVisitor::visit_pattern(AST::PatternNode *p_pattern) {
	walker.climb_inheritance(p_pattern);
}
void HierarchicalWalkerVisitor::visit_preload(AST::PreloadNode *p_preload) {
	walker.climb_inheritance(p_preload);
}
void HierarchicalWalkerVisitor::visit_return(AST::ReturnNode *p_return) {
	walker.climb_inheritance(p_return);
}
void HierarchicalWalkerVisitor::visit_self(AST::SelfNode *p_self) {
	walker.climb_inheritance(p_self);
}
void HierarchicalWalkerVisitor::visit_signal(AST::SignalNode *p_signal) {
	walker.climb_inheritance(p_signal);
}
void HierarchicalWalkerVisitor::visit_subscript(AST::SubscriptNode *p_subscript) {
	walker.climb_inheritance(p_subscript);
}
void HierarchicalWalkerVisitor::visit_suite(AST::SuiteNode *p_suite) {
	walker.climb_inheritance(p_suite);
}
void HierarchicalWalkerVisitor::visit_ternary_op(AST::TernaryOpNode *p_ternary_op) {
	walker.climb_inheritance(p_ternary_op);
}
void HierarchicalWalkerVisitor::visit_type(AST::TypeNode *p_type) {
	walker.climb_inheritance(p_type);
}
void HierarchicalWalkerVisitor::visit_type_test(AST::TypeTestNode *p_type_test) {
	walker.climb_inheritance(p_type_test);
}
void HierarchicalWalkerVisitor::visit_unary_op(AST::UnaryOpNode *p_unary_op) {
	walker.climb_inheritance(p_unary_op);
}
void HierarchicalWalkerVisitor::visit_variable(AST::VariableNode *p_variable) {
	walker.climb_inheritance(p_variable);
}
void HierarchicalWalkerVisitor::visit_while(AST::WhileNode *p_while) {
	walker.climb_inheritance(p_while);
}
// [End] Every *previous* `visit` only calls `climb_inheritance`.

// Non node API.
void HierarchicalWalkerVisitor::visit_member(AST::ClassNode::Member *p_member) {
	walker.walk_class_member(p_member);
}

void HierarchicalWalkerVisitor::visit_statement(AST::Node *p_node) {
	walker.walk_statement(p_node);
}
