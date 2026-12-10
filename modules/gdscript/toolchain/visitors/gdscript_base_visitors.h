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

// Default behavior is to do nothing
class BaseVisitor {
public:
	virtual void visit_annotation(const GDScriptAST::AnnotationNode *p_annotation) {}
	virtual void visit_assignable(const GDScriptAST::AssignableNode *p_assignable) {}
	virtual void visit_array(const GDScriptAST::ArrayNode *p_array) {}
	virtual void visit_assert(const GDScriptAST::AssertNode *p_assert) {}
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

	// visitors entry point;
	void visit_tree(const GDScriptAST::Node *p_node);
	virtual ~BaseVisitor() = 0;
};

class NodeWalkerVisitor : public BaseVisitor {
public:
	virtual void visit_annotation(const GDScriptAST::AnnotationNode *p_annotation) override;
	virtual void visit_assignable(const GDScriptAST::AssignableNode *p_assignable) override;
	virtual void visit_array(const GDScriptAST::ArrayNode *p_array) override;
	virtual void visit_assert(const GDScriptAST::AssertNode *p_assert) override;
	virtual void visit_assignment(const GDScriptAST::AssignmentNode *p_assignment) override;
	virtual void visit_await(const GDScriptAST::AwaitNode *p_await) override;
	virtual void visit_binary_op(const GDScriptAST::BinaryOpNode *p_binary_op) override;
	virtual void visit_call(const GDScriptAST::CallNode *p_call) override;
	virtual void visit_cast(const GDScriptAST::CastNode *p_cast) override;
	virtual void visit_class(const GDScriptAST::ClassNode *p_class) override;
	virtual void visit_constant(const GDScriptAST::ConstantNode *p_constant) override;
	virtual void visit_dictionary(const GDScriptAST::DictionaryNode *p_dictionary) override;
	virtual void visit_expression(const GDScriptAST::ExpressionNode *p_expression) override;
	virtual void visit_enum(const GDScriptAST::EnumNode *p_enum) override;
	virtual void visit_for(const GDScriptAST::ForNode *p_for) override;
	virtual void visit_function(const GDScriptAST::FunctionNode *p_function) override;
	virtual void visit_if(const GDScriptAST::IfNode *p_if) override;
	virtual void visit_lambda(const GDScriptAST::LambdaNode *p_lambda) override;
	virtual void visit_match(const GDScriptAST::MatchNode *p_match) override;
	virtual void visit_match_branch(const GDScriptAST::MatchBranchNode *p_match_branch) override;
	virtual void visit_parameter(const GDScriptAST::ParameterNode *p_parameter) override;
	virtual void visit_pattern(const GDScriptAST::PatternNode *p_pattern) override;
	virtual void visit_preload(const GDScriptAST::PreloadNode *p_preload) override;
	virtual void visit_return(const GDScriptAST::ReturnNode *p_return) override;
	virtual void visit_signal(const GDScriptAST::SignalNode *p_signal) override;
	virtual void visit_subscript(const GDScriptAST::SubscriptNode *p_subscript) override;
	virtual void visit_suite(const GDScriptAST::SuiteNode *p_suite) override;
	virtual void visit_ternary_op(const GDScriptAST::TernaryOpNode *p_ternary_op) override;
	virtual void visit_type(const GDScriptAST::TypeNode *p_type) override;
	virtual void visit_type_test(const GDScriptAST::TypeTestNode *p_type_test) override;
	virtual void visit_unary_op(const GDScriptAST::UnaryOpNode *p_unary_op) override;
	virtual void visit_variable(const GDScriptAST::VariableNode *p_variable) override;
	virtual void visit_while(const GDScriptAST::WhileNode *p_while) override;

	// It's interesting to have some more entry points
	virtual void visit_statement(const GDScriptAST::Node *p_statement);
	virtual void walk_array_element(const GDScriptAST::ExpressionNode *p_array_element);
	virtual void walk_assert_condition(const GDScriptAST::AssertNode *p_assert);
	virtual void walk_assert_message(const GDScriptAST::AssertNode *p_assert);
	virtual void walk_assignable_identifier(const GDScriptAST::AssignableNode *p_assignable);
	virtual void walk_assignable_datatype_specifier(const GDScriptAST::AssignableNode *p_assignable);
	virtual void walk_assignable_initializer(const GDScriptAST::AssignableNode *p_assignable);
	virtual void walk_assignment_assignee(const GDScriptAST::AssignmentNode *p_assignment);
	virtual void walk_assignment_assigned(const GDScriptAST::AssignmentNode *p_assignment);
	virtual void walk_binary_op_left_operand(const GDScriptAST::BinaryOpNode *p_binary_op);
	virtual void walk_binary_op_right_operand(const GDScriptAST::BinaryOpNode *p_binary_op);
	virtual void walk_call_callee(const GDScriptAST::CallNode *p_call);
	virtual void walk_call_arguments(const GDScriptAST::CallNode *p_call);
	virtual void walk_call_argument(const GDScriptAST::ExpressionNode *p_call_argument);
	virtual void walk_cast_operand(const GDScriptAST::CastNode *p_cast);
	virtual void walk_cast_cast_type(const GDScriptAST::CastNode *p_cast);
	virtual void walk_class_annotations(const GDScriptAST::ClassNode *p_class);
	virtual void walk_class_identifier(const GDScriptAST::ClassNode *p_class);
	virtual void walk_class_members(const GDScriptAST::ClassNode *p_class);
	virtual void walk_class_member(const GDScriptAST::ClassNode::Member *p_class_member);
	virtual void walk_dictionary_element(const GDScriptAST::DictionaryNode::Pair *p_dictionary_element);
	virtual void walk_dictionary_element_key(const GDScriptAST::DictionaryNode::Pair *p_dictionary_element);
	virtual void walk_dictionary_element_value(const GDScriptAST::DictionaryNode::Pair *p_dictionary_element);
	virtual void walk_enum_identifier(const GDScriptAST::EnumNode *p_enum);
	virtual void walk_enum_values(const GDScriptAST::EnumNode *p_enum);
	virtual void walk_enum_value(const GDScriptAST::EnumNode::Value *p_enum_value);
	virtual void walk_enum_value_identifier(const GDScriptAST::EnumNode::Value *p_enum_value);
	virtual void walk_enum_value_custom_value(const GDScriptAST::EnumNode::Value *p_enum_value);

	virtual void walk_for_variable(const GDScriptAST::ForNode *p_for);
	virtual void walk_for_datatype_specifier(const GDScriptAST::ForNode *p_for);
	virtual void walk_for_list(const GDScriptAST::ForNode *p_for);
	virtual void walk_for_loop(const GDScriptAST::ForNode *p_for);
};
