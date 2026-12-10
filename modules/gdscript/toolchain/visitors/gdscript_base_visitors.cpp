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

void BaseVisitor::visit_tree(const GDScriptAST::Node *p_node) {
	p_node->accept_visitor(this);
}

BaseVisitor::~BaseVisitor() {}

void NodeWalkerVisitor::visit_annotation(const AST::AnnotationNode *p_annotation) {
	for (uint32_t i = 0; i < p_annotation->arguments.size(); ++i) {
		p_annotation->arguments[i]->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_array(const AST::ArrayNode *p_array) {
	for (uint32_t i = 0; i < p_array->elements.size(); i++) {
		walk_array_element(p_array->elements[i]);
	}
}

void NodeWalkerVisitor::walk_array_element(const AST::ExpressionNode *p_array_element) {
	p_array_element->accept_visitor(this);
}

void NodeWalkerVisitor::visit_assert(const AST::AssertNode *p_assert) {
	walk_assert_condition(p_assert);
	walk_assert_message(p_assert);
}

void NodeWalkerVisitor::walk_assert_condition(const AST::AssertNode *p_assert) {
	p_assert->condition->accept_visitor(this);
}

void NodeWalkerVisitor::walk_assert_message(const AST::AssertNode *p_assert) {
	if (p_assert->message != nullptr) {
		p_assert->message->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_assignable(const AST::AssignableNode *p_assignable) {
	walk_assignable_identifier(p_assignable);
	walk_assignable_datatype_specifier(p_assignable);
	walk_assignable_initializer(p_assignable);
}

void NodeWalkerVisitor::walk_assignable_identifier(const AST::AssignableNode *p_assignable) {
	p_assignable->identifier->accept_visitor(this);
}

void NodeWalkerVisitor::walk_assignable_datatype_specifier(const AST::AssignableNode *p_assignable) {
	if (p_assignable->datatype_specifier != nullptr) {
		p_assignable->datatype_specifier->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_assignable_initializer(const AST::AssignableNode *p_assignable) {
	if (p_assignable->initializer != nullptr) {
		p_assignable->initializer->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_assignment(const AST::AssignmentNode *p_assignment) {
	walk_assignment_assignee(p_assignment);
	walk_assignment_assigned(p_assignment);
}

void NodeWalkerVisitor::walk_assignment_assignee(const AST::AssignmentNode *p_assignment) {
	p_assignment->assignee->accept_visitor(this);
}

void NodeWalkerVisitor::walk_assignment_assigned(const AST::AssignmentNode *p_assignment) {
	p_assignment->assigned_value->accept_visitor(this);
}

void NodeWalkerVisitor::visit_await(const AST::AwaitNode *p_await) {
	p_await->to_await->accept_visitor(this);
}

void NodeWalkerVisitor::visit_binary_op(const AST::BinaryOpNode *p_binary_op) {
	walk_binary_op_left_operand(p_binary_op);
	walk_binary_op_right_operand(p_binary_op);
}

void NodeWalkerVisitor::walk_binary_op_left_operand(const AST::BinaryOpNode *p_binary_op) {
	p_binary_op->left_operand->accept_visitor(this);
}

void NodeWalkerVisitor::walk_binary_op_right_operand(const AST::BinaryOpNode *p_binary_op) {
	p_binary_op->right_operand->accept_visitor(this);
}

void NodeWalkerVisitor::visit_call(const AST::CallNode *p_call) {
	walk_call_callee(p_call);
	walk_call_arguments(p_call);
}

void NodeWalkerVisitor::walk_call_callee(const AST::CallNode *p_call) {
	if (p_call->callee != nullptr) {
		p_call->callee->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_call_arguments(const AST::CallNode *p_call) {
	for (uint32_t i = 0; i < p_call->arguments.size(); i++) {
		walk_call_argument(p_call->arguments[i]);
	}
}

void NodeWalkerVisitor::walk_call_argument(const AST::ExpressionNode *p_call_argument) {
	p_call_argument->accept_visitor(this);
}

void NodeWalkerVisitor::visit_cast(const AST::CastNode *p_cast) {
	walk_cast_operand(p_cast);
	walk_cast_cast_type(p_cast);
}

void NodeWalkerVisitor::walk_cast_operand(const AST::CastNode *p_cast) {
	p_cast->operand->accept_visitor(this);
}

void NodeWalkerVisitor::walk_cast_cast_type(const AST::CastNode *p_cast) {
	p_cast->cast_type->accept_visitor(this);
}

void NodeWalkerVisitor::visit_class(const AST::ClassNode *p_class) {
	walk_class_annotations(p_class);
	walk_class_identifier(p_class);
	walk_class_members(p_class);
}

void NodeWalkerVisitor::walk_class_annotations(const AST::ClassNode *p_class) {
	for (const AST::AnnotationNode *E : p_class->annotations) {
		E->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_class_identifier(const AST::ClassNode *p_class) {
	if (p_class->identifier != nullptr) {
		p_class->identifier->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_class_members(const AST::ClassNode *p_class) {
	for (const AST::ClassNode::Member &member : p_class->members) {
		walk_class_member(&member);
	}
}

void NodeWalkerVisitor::walk_class_member(const AST::ClassNode::Member *p_class_member) {
	switch (p_class_member->type) {
		case AST::ClassNode::Member::CLASS:
			p_class_member->m_class->accept_visitor(this);
			break;
		case AST::ClassNode::Member::VARIABLE:
			p_class_member->variable->accept_visitor(this);
			break;
		case AST::ClassNode::Member::CONSTANT:
			p_class_member->constant->accept_visitor(this);
			break;
		case AST::ClassNode::Member::SIGNAL:
			p_class_member->signal->accept_visitor(this);
			break;
		case AST::ClassNode::Member::FUNCTION:
			p_class_member->function->accept_visitor(this);
			break;
		case AST::ClassNode::Member::ENUM:
			p_class_member->m_enum->accept_visitor(this);
			break;
		case AST::ClassNode::Member::ENUM_VALUE:
			break; // Nothing. Will be visited by enum.
		case AST::ClassNode::Member::GROUP:
			break; // Nothing. Groups are only used by inspector.
		case AST::ClassNode::Member::UNDEFINED:
			break;
	}
}

void NodeWalkerVisitor::visit_constant(const AST::ConstantNode *p_constant) {
	visit_assignable(p_constant); // superclass
}

void NodeWalkerVisitor::visit_dictionary(const AST::DictionaryNode *p_dictionary) {
	for (const AST::DictionaryNode::Pair &element : p_dictionary->elements) {
		walk_dictionary_element(&element);
	}
}

void NodeWalkerVisitor::walk_dictionary_element(const AST::DictionaryNode::Pair *p_dictionary_element) {
	walk_dictionary_element_key(p_dictionary_element);
	walk_dictionary_element_value(p_dictionary_element);
}

void NodeWalkerVisitor::walk_dictionary_element_key(const AST::DictionaryNode::Pair *p_dictionary_element) {
	p_dictionary_element->key->accept_visitor(this);
}

void NodeWalkerVisitor::walk_dictionary_element_value(const AST::DictionaryNode::Pair *p_dictionary_element) {
	p_dictionary_element->value->accept_visitor(this);
}

void NodeWalkerVisitor::visit_expression(const AST::ExpressionNode *p_expression) {
	p_expression->accept_visitor(this);
}

void NodeWalkerVisitor::visit_enum(const AST::EnumNode *p_enum) {
	walk_enum_identifier(p_enum);
	walk_enum_values(p_enum);
}

void NodeWalkerVisitor::walk_enum_identifier(const AST::EnumNode *p_enum) {
	if (p_enum->identifier != nullptr) {
		p_enum->identifier->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_enum_values(const AST::EnumNode *p_enum) {
	for (const AST::EnumNode::Value &item : p_enum->values) {
		walk_enum_value(&item);
	}
}

void NodeWalkerVisitor::walk_enum_value(const AST::EnumNode::Value *p_enum_value) {
	walk_enum_value_identifier(p_enum_value);
	walk_enum_value_custom_value(p_enum_value);
}

void NodeWalkerVisitor::walk_enum_value_identifier(const AST::EnumNode::Value *p_enum_value) {
	p_enum_value->identifier->accept_visitor(this);
}

void NodeWalkerVisitor::walk_enum_value_custom_value(const AST::EnumNode::Value *p_enum_value) {
	if (p_enum_value->custom_value != nullptr) {
		p_enum_value->custom_value->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_for(const AST::ForNode *p_for) {
	walk_for_variable(p_for);
	walk_for_datatype_specifier(p_for);
	walk_for_list(p_for);
	walk_for_loop(p_for);
}

void NodeWalkerVisitor::walk_for_variable(const AST::ForNode *p_for) {
	p_for->variable->accept_visitor(this);
}

void NodeWalkerVisitor::walk_for_datatype_specifier(const AST::ForNode *p_for) {
	if (p_for->datatype_specifier) {
		p_for->datatype_specifier->accept_visitor(this);
	}
}

void NodeWalkerVisitor::walk_for_list(const AST::ForNode *p_for) {
	p_for->list->accept_visitor(this);
}

void NodeWalkerVisitor::walk_for_loop(const AST::ForNode *p_for) {
	p_for->loop->accept_visitor(this);
}

void NodeWalkerVisitor::visit_function(const AST::FunctionNode *p_function) {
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

void NodeWalkerVisitor::visit_if(const AST::IfNode *p_if) {
	p_if->condition->accept_visitor(this);
	p_if->true_block->accept_visitor(this);
	if (p_if->false_block != nullptr) {
		p_if->false_block->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_lambda(const AST::LambdaNode *p_lambda) {
	// Missing capture
	p_lambda->function->accept_visitor(this);
}

void NodeWalkerVisitor::visit_match(const AST::MatchNode *p_match) {
	p_match->test->accept_visitor(this);
	for (const AST::MatchBranchNode *branch : p_match->branches) {
		branch->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_match_branch(const AST::MatchBranchNode *p_match_branch) {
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

void NodeWalkerVisitor::visit_pattern(const AST::PatternNode *p_pattern) {
	// TODO PMI
}

void NodeWalkerVisitor::visit_preload(const AST::PreloadNode *p_preload) {
	p_preload->path->accept_visitor(this);
}

void NodeWalkerVisitor::visit_return(const AST::ReturnNode *p_return) {
	if (p_return->return_value != nullptr) {
		p_return->return_value->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_signal(const AST::SignalNode *p_signal) {
	p_signal->identifier->accept_visitor(this);
	for (const AST::ParameterNode *param : p_signal->parameters) {
		param->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_subscript(const AST::SubscriptNode *p_subscript) {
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
	for (const AST::Node *stmt : p_suite->statements) {
		visit_statement(stmt);
	}
}

void NodeWalkerVisitor::visit_statement(const AST::Node *p_node) {
	if (p_node->is_expression()) {
		visit_expression(static_cast<const AST::ExpressionNode *>(p_node));
	} else {
		p_node->accept_visitor(this);
	}
}

void NodeWalkerVisitor::visit_ternary_op(const AST::TernaryOpNode *p_ternary_op) {
	p_ternary_op->true_expr->accept_visitor(this);
	p_ternary_op->condition->accept_visitor(this);
	p_ternary_op->false_expr->accept_visitor(this);
}

void NodeWalkerVisitor::visit_type(const AST::TypeNode *p_type) {
	for (uint32_t i = 0; i < p_type->type_chain.size(); i++) {
		p_type->type_chain[i]->accept_visitor(this);
	}
	// Missing containers_types
}

void NodeWalkerVisitor::visit_type_test(const AST::TypeTestNode *p_type_test) {
	p_type_test->operand->accept_visitor(this);
	p_type_test->test_type->accept_visitor(this);
}

void NodeWalkerVisitor::visit_unary_op(const AST::UnaryOpNode *p_unary_op) {
	p_unary_op->operand->accept_visitor(this);
}

void NodeWalkerVisitor::visit_variable(const AST::VariableNode *p_variable) {
	for (const AST::AnnotationNode *E : p_variable->annotations) {
		E->accept_visitor(this);
	}
	visit_assignable(p_variable); // superclass
	if (p_variable->getter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->getter->body->accept_visitor(this);
		} else {
			p_variable->getter_pointer->accept_visitor(this);
		}
	}
	if (p_variable->setter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			if (p_variable->setter_parameter != nullptr) {
				p_variable->setter_parameter->accept_visitor(this);
			}
			p_variable->setter->body->accept_visitor(this);
		} else {
			p_variable->setter_pointer->accept_visitor(this);
		}
	}
}

void NodeWalkerVisitor::visit_while(const AST::WhileNode *p_while) {
	p_while->condition->accept_visitor(this);
	p_while->loop->accept_visitor(this);
}
