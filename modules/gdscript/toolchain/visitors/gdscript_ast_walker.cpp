/**************************************************************************/
/*  gdscript_ast_walker.cpp                                               */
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

#include "gdscript_ast_walker.h"

#include "gdscript_base_visitors.h"

namespace AST = GDScriptAST;

// Keep in sync with non const version
// [Start] Children walking.
void ASTConstWalker::walk_annotation_children(const AST::AnnotationNode *p_annotation) {
	for (uint32_t i = 0; i < p_annotation->arguments.size(); ++i) {
		p_annotation->arguments[i]->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_array_children(const AST::ArrayNode *p_array) {
	for (uint32_t i = 0; i < p_array->elements.size(); i++) {
		p_array->elements[i]->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_assert_children(const AST::AssertNode *p_assert) {
	if (p_assert->condition != nullptr) {
		p_assert->condition->accept_visitor(visitor);
	}
	if (p_assert->message != nullptr) {
		p_assert->message->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_assignment_children(const AST::AssignmentNode *p_assignment) {
	if (p_assignment->assignee != nullptr) {
		p_assignment->assignee->accept_visitor(visitor);
	}
	if (p_assignment->assigned_value != nullptr) {
		p_assignment->assigned_value->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_await_children(const AST::AwaitNode *p_await) {
	if (p_await->to_await != nullptr) {
		p_await->to_await->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_binary_op_children(const AST::BinaryOpNode *p_binary_op) {
	if (p_binary_op->left_operand != nullptr) {
		p_binary_op->left_operand->accept_visitor(visitor);
	}
	if (p_binary_op->right_operand != nullptr) {
		p_binary_op->right_operand->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_call_children(const AST::CallNode *p_call) {
	if (p_call->callee != nullptr) {
		p_call->callee->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_call->arguments.size(); i++) {
		p_call->arguments[i]->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_cast_children(const AST::CastNode *p_cast) {
	if (p_cast->operand != nullptr) {
		p_cast->operand->accept_visitor(visitor);
	}
	if (p_cast->cast_type != nullptr) {
		p_cast->cast_type->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_statement(const AST::Node *p_statement) {
	p_statement->accept_visitor(visitor);
}

void ASTConstWalker::walk_class_member(const AST::ClassNode::Member *p_member) {
	switch (p_member->type) {
		case AST::ClassNode::Member::CLASS:
			p_member->m_class->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::VARIABLE:
			p_member->variable->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::CONSTANT:
			p_member->constant->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::SIGNAL:
			p_member->signal->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::FUNCTION:
			p_member->function->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::ENUM:
			p_member->m_enum->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::ENUM_VALUE:
			break; // Nothing. Will be visited by enum.
		case AST::ClassNode::Member::GROUP:
			break; // Nothing. Groups are only used by inspector.
		case AST::ClassNode::Member::UNDEFINED:
			break;
	}
}

void ASTConstWalker::walk_class_children(const AST::ClassNode *p_class) {
	for (const AST::AnnotationNode *E : p_class->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_class->identifier != nullptr) {
		p_class->identifier->accept_visitor(visitor);
	}
	for (const AST::ClassNode::Member &m : p_class->members) {
		walk_class_member(&m);
	}
}

void ASTConstWalker::walk_dictionary_children(const AST::DictionaryNode *p_dictionary) {
	for (const AST::DictionaryNode::Pair &element : p_dictionary->elements) {
		if (element.key != nullptr) {
			element.key->accept_visitor(visitor);
		}
		if (element.value != nullptr) {
			element.value->accept_visitor(visitor);
		}
	}
}

void ASTConstWalker::walk_enum_children(const AST::EnumNode *p_enum) {
	if (p_enum->identifier != nullptr) {
		p_enum->identifier->accept_visitor(visitor);
	}
	for (const AST::EnumNode::Value &item : p_enum->values) {
		item.identifier->accept_visitor(visitor);
		if (item.custom_value != nullptr) {
			item.custom_value->accept_visitor(visitor);
		}
	}
}

void ASTConstWalker::walk_for_children(const AST::ForNode *p_for) {
	if (p_for->variable != nullptr) {
		p_for->variable->accept_visitor(visitor);
	}
	if (p_for->datatype_specifier) {
		p_for->datatype_specifier->accept_visitor(visitor);
	}
	if (p_for->list != nullptr) {
		p_for->list->accept_visitor(visitor);
	}
	if (p_for->loop != nullptr) {
		p_for->loop->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_function_children(const AST::FunctionNode *p_function) {
	for (const AST::AnnotationNode *E : p_function->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_function->identifier) {
		p_function->identifier->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_function->parameters.size(); i++) {
		p_function->parameters[i]->accept_visitor(visitor);
	}
	if (p_function->rest_parameter) {
		p_function->rest_parameter->accept_visitor(visitor);
	}
	if (p_function->return_type) {
		p_function->return_type->accept_visitor(visitor);
	}
	if (p_function->body != nullptr) {
		p_function->body->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_if_children(const AST::IfNode *p_if) {
	if (p_if->condition != nullptr) {
		p_if->condition->accept_visitor(visitor);
	}
	if (p_if->true_block != nullptr) {
		p_if->true_block->accept_visitor(visitor);
	}
	if (p_if->false_block != nullptr) {
		p_if->false_block->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_lambda_children(const AST::LambdaNode *p_lambda) {
	if (p_lambda->function != nullptr) {
		p_lambda->function->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_match_children(const AST::MatchNode *p_match) {
	if (p_match->test != nullptr) {
		p_match->test->accept_visitor(visitor);
	}
	for (const AST::MatchBranchNode *branch : p_match->branches) {
		branch->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_match_branch_children(const AST::MatchBranchNode *p_match_branch) {
	for (uint32_t i = 0; i < p_match_branch->patterns.size(); i++) {
		p_match_branch->patterns[i]->accept_visitor(visitor);
	}
	if (p_match_branch->block != nullptr) {
		p_match_branch->block->accept_visitor(visitor);
	}
	if (p_match_branch->guard_body != nullptr) {
		p_match_branch->guard_body->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_pattern_children(const AST::PatternNode *p_pattern) {
	switch (p_pattern->pattern_type) {
		case AST::PatternNode::PT_LITERAL:
			p_pattern->literal->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_BIND:
			p_pattern->bind->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_EXPRESSION:
			p_pattern->expression->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_ARRAY:
			for (uint32_t i = 0; i < p_pattern->array.size(); i++) {
				p_pattern->array[i]->accept_visitor(visitor);
			}
			break;
		case AST::PatternNode::PT_DICTIONARY:
			for (uint32_t i = 0; i < p_pattern->dictionary.size(); i++) {
				const AST::PatternNode::Pair element = p_pattern->dictionary[i];
				if (element.key != nullptr) {
					element.key->accept_visitor(visitor);
					if (element.value_pattern != nullptr) {
						element.value_pattern->accept_visitor(visitor);
					}
				}
			}
			break;
		case AST::PatternNode::PT_WILDCARD:
		case AST::PatternNode::PT_REST:
			break;
	}
}

void ASTConstWalker::walk_preload_children(const AST::PreloadNode *p_preload) {
	if (p_preload->path != nullptr) {
		p_preload->path->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_return_children(const AST::ReturnNode *p_return) {
	if (p_return->return_value != nullptr) {
		p_return->return_value->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_signal_children(const AST::SignalNode *p_signal) {
	if (p_signal->identifier != nullptr) {
		p_signal->identifier->accept_visitor(visitor);
	}
	for (const AST::ParameterNode *param : p_signal->parameters) {
		param->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_subscript_children(const AST::SubscriptNode *p_subscript) {
	if (p_subscript->base != nullptr) {
		p_subscript->base->accept_visitor(visitor);
	}
	if (p_subscript->is_attribute) {
		p_subscript->attribute->accept_visitor(visitor);
	} else {
		if (p_subscript->index != nullptr) {
			p_subscript->index->accept_visitor(visitor);
		}
	}
}

void ASTConstWalker::walk_suite_children(const AST::SuiteNode *p_suite) {
	for (const AST::Node *stmt : p_suite->statements) {
		visitor->visit_statement(stmt);
	}
}

void ASTConstWalker::walk_ternary_op_children(const AST::TernaryOpNode *p_ternary_op) {
	if (p_ternary_op->true_expr != nullptr) {
		p_ternary_op->true_expr->accept_visitor(visitor);
	}
	if (p_ternary_op->condition != nullptr) {
		p_ternary_op->condition->accept_visitor(visitor);
	}
	if (p_ternary_op->false_expr != nullptr) {
		p_ternary_op->false_expr->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_type_children(const AST::TypeNode *p_type) {
	for (uint32_t i = 0; i < p_type->type_chain.size(); i++) {
		p_type->type_chain[i]->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_type->container_types.size(); i++) {
		p_type->container_types[i]->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_type_test_children(const AST::TypeTestNode *p_type_test) {
	if (p_type_test->operand != nullptr) {
		p_type_test->operand->accept_visitor(visitor);
	}
	if (p_type_test->test_type != nullptr) {
		p_type_test->test_type->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_unary_op_children(const AST::UnaryOpNode *p_unary_op) {
	if (p_unary_op->operand != nullptr) {
		p_unary_op->operand->accept_visitor(visitor);
	}
}

void ASTConstWalker::walk_variable_children(const AST::VariableNode *p_variable) {
	walk_assignable_children(p_variable);
	for (const AST::AnnotationNode *E : p_variable->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_variable->getter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->getter->accept_visitor(visitor);
		} else {
			p_variable->getter_pointer->accept_visitor(visitor);
		}
	}
	if (p_variable->setter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->setter->accept_visitor(visitor);
		} else {
			p_variable->setter_pointer->accept_visitor(visitor);
		}
	}
}

void ASTConstWalker::walk_while_children(const AST::WhileNode *p_while) {
	if (p_while->condition != nullptr) {
		p_while->condition->accept_visitor(visitor);
	}
	if (p_while->loop != nullptr) {
		p_while->loop->accept_visitor(visitor);
	}
}
// [End] Children walking.

// Superclasses with children.
void ASTConstWalker::walk_assignable_children(const AST::AssignableNode *p_assignable) {
	if (p_assignable->identifier != nullptr) {
		p_assignable->identifier->accept_visitor(visitor);
	}
	if (p_assignable->datatype_specifier != nullptr) {
		p_assignable->datatype_specifier->accept_visitor(visitor);
	}
	if (p_assignable->initializer != nullptr) {
		p_assignable->initializer->accept_visitor(visitor);
	}
}

// Dynamic dispatch to walk_X_children.
void ASTConstWalker::walk_children(const AST::Node *p_node) {
	switch (p_node->type) {
			// No children.
		case AST::Node::BREAK:
		case AST::Node::BREAKPOINT:
		case AST::Node::CONTINUE:
		case AST::Node::IDENTIFIER:
		case AST::Node::GET_NODE:
		case AST::Node::LITERAL:
		case AST::Node::PASS:
		case AST::Node::SELF:
			break;
			// Assignable nodes without children.
		case AST::Node::PARAMETER:
		case AST::Node::CONSTANT:
			walk_assignable_children(reinterpret_cast<const AST::AssignableNode *>(p_node));
			break;

		// Basic case, each `TYPE` calls `walk_TYPE_children`.
		case AST::Node::ANNOTATION:
			walk_annotation_children(reinterpret_cast<const AST::AnnotationNode *>(p_node));
			break;
		case AST::Node::ARRAY:
			walk_array_children(reinterpret_cast<const AST::ArrayNode *>(p_node));
			break;
		case AST::Node::ASSERT:
			walk_assert_children(reinterpret_cast<const AST::AssertNode *>(p_node));
			break;
		case AST::Node::ASSIGNMENT:
			walk_assignment_children(reinterpret_cast<const AST::AssignmentNode *>(p_node));
			break;
		case AST::Node::AWAIT:
			walk_await_children(reinterpret_cast<const AST::AwaitNode *>(p_node));
			break;
		case AST::Node::BINARY_OPERATOR:
			walk_binary_op_children(reinterpret_cast<const AST::BinaryOpNode *>(p_node));
			break;
		case AST::Node::CALL:
			walk_call_children(reinterpret_cast<const AST::CallNode *>(p_node));
			break;
		case AST::Node::CAST:
			walk_cast_children(reinterpret_cast<const AST::CastNode *>(p_node));
			break;
		case AST::Node::CLASS:
			walk_class_children(reinterpret_cast<const AST::ClassNode *>(p_node));
			break;
		case AST::Node::DICTIONARY:
			walk_dictionary_children(reinterpret_cast<const AST::DictionaryNode *>(p_node));
			break;
		case AST::Node::ENUM:
			walk_enum_children(reinterpret_cast<const AST::EnumNode *>(p_node));
			break;
		case AST::Node::FOR:
			walk_for_children(reinterpret_cast<const AST::ForNode *>(p_node));
			break;
		case AST::Node::FUNCTION:
			walk_function_children(reinterpret_cast<const AST::FunctionNode *>(p_node));
			break;
		case AST::Node::IF:
			walk_if_children(reinterpret_cast<const AST::IfNode *>(p_node));
			break;
		case AST::Node::LAMBDA:
			walk_lambda_children(reinterpret_cast<const AST::LambdaNode *>(p_node));
			break;
		case AST::Node::MATCH:
			walk_match_children(reinterpret_cast<const AST::MatchNode *>(p_node));
			break;
		case AST::Node::MATCH_BRANCH:
			walk_match_branch_children(reinterpret_cast<const AST::MatchBranchNode *>(p_node));
			break;
		case AST::Node::PATTERN:
			walk_pattern_children(reinterpret_cast<const AST::PatternNode *>(p_node));
			break;
		case AST::Node::PRELOAD:
			walk_preload_children(reinterpret_cast<const AST::PreloadNode *>(p_node));
			break;
		case AST::Node::RETURN:
			walk_return_children(reinterpret_cast<const AST::ReturnNode *>(p_node));
			break;
		case AST::Node::SIGNAL:
			walk_signal_children(reinterpret_cast<const AST::SignalNode *>(p_node));
			break;
		case AST::Node::SUBSCRIPT:
			walk_subscript_children(reinterpret_cast<const AST::SubscriptNode *>(p_node));
			break;
		case AST::Node::SUITE:
			walk_suite_children(reinterpret_cast<const AST::SuiteNode *>(p_node));
			break;
		case AST::Node::TERNARY_OPERATOR:
			walk_ternary_op_children(reinterpret_cast<const AST::TernaryOpNode *>(p_node));
			break;
		case AST::Node::TYPE:
			walk_type_children(reinterpret_cast<const AST::TypeNode *>(p_node));
			break;
		case AST::Node::TYPE_TEST:
			walk_type_test_children(reinterpret_cast<const AST::TypeTestNode *>(p_node));
			break;
		case AST::Node::UNARY_OPERATOR:
			walk_unary_op_children(reinterpret_cast<const AST::UnaryOpNode *>(p_node));
			break;
		case AST::Node::VARIABLE:
			walk_variable_children(reinterpret_cast<const AST::VariableNode *>(p_node));
			break;
		case AST::Node::WHILE:
			walk_while_children(reinterpret_cast<const AST::WhileNode *>(p_node));
			break;
		case AST::Node::NONE:
		default:
			print_error("There be dragons");
	}
}

// Climb to superclasses.
void ASTConstWalker::climb_to_assignable(const AST::AssignableNode *p_assignable) {
	climb_to_node(p_assignable);
	visitor->visit_assignable(p_assignable);
}

void ASTConstWalker::climb_to_expression(const AST::ExpressionNode *p_expression) {
	climb_to_node(p_expression);
	visitor->visit_expression(p_expression);
}

void ASTConstWalker::climb_to_node(const AST::Node *p_node) {
	visitor->visit_node(p_node);
}

// Entry point for climbing.
void ASTConstWalker::climb_inheritance(const AST::AssignableNode *p_assignable) {
	climb_to_assignable(p_assignable);
}

void ASTConstWalker::climb_inheritance(const AST::ExpressionNode *p_expression) {
	climb_to_expression(p_expression);
}

void ASTConstWalker::climb_inheritance(const AST::Node *p_node) {
	climb_to_node(p_node);
}
// [End] const version

// ###############################################################

// Keep in sync with const version !
// [Start] Children walking.
void ASTWalker::walk_annotation_children(AST::AnnotationNode *p_annotation) {
	for (uint32_t i = 0; i < p_annotation->arguments.size(); ++i) {
		p_annotation->arguments[i]->accept_visitor(visitor);
	}
}

void ASTWalker::walk_array_children(AST::ArrayNode *p_array) {
	for (uint32_t i = 0; i < p_array->elements.size(); i++) {
		p_array->elements[i]->accept_visitor(visitor);
	}
}

void ASTWalker::walk_assert_children(AST::AssertNode *p_assert) {
	if (p_assert->condition != nullptr) {
		p_assert->condition->accept_visitor(visitor);
	}
	if (p_assert->message != nullptr) {
		p_assert->message->accept_visitor(visitor);
	}
}

void ASTWalker::walk_assignment_children(AST::AssignmentNode *p_assignment) {
	if (p_assignment->assignee != nullptr) {
		p_assignment->assignee->accept_visitor(visitor);
	}
	if (p_assignment->assigned_value != nullptr) {
		p_assignment->assigned_value->accept_visitor(visitor);
	}
}

void ASTWalker::walk_await_children(AST::AwaitNode *p_await) {
	if (p_await->to_await != nullptr) {
		p_await->to_await->accept_visitor(visitor);
	}
}

void ASTWalker::walk_binary_op_children(AST::BinaryOpNode *p_binary_op) {
	if (p_binary_op->left_operand != nullptr) {
		p_binary_op->left_operand->accept_visitor(visitor);
	}
	if (p_binary_op->right_operand != nullptr) {
		p_binary_op->right_operand->accept_visitor(visitor);
	}
}

void ASTWalker::walk_call_children(AST::CallNode *p_call) {
	if (p_call->callee != nullptr) {
		p_call->callee->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_call->arguments.size(); i++) {
		p_call->arguments[i]->accept_visitor(visitor);
	}
}

void ASTWalker::walk_cast_children(AST::CastNode *p_cast) {
	if (p_cast->operand != nullptr) {
		p_cast->operand->accept_visitor(visitor);
	}
	if (p_cast->cast_type != nullptr) {
		p_cast->cast_type->accept_visitor(visitor);
	}
}

void ASTWalker::walk_statement(AST::Node *p_statement) {
	p_statement->accept_visitor(visitor);
}

void ASTWalker::walk_class_member(AST::ClassNode::Member *p_member) {
	switch (p_member->type) {
		case AST::ClassNode::Member::CLASS:
			p_member->m_class->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::VARIABLE:
			p_member->variable->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::CONSTANT:
			p_member->constant->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::SIGNAL:
			p_member->signal->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::FUNCTION:
			p_member->function->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::ENUM:
			p_member->m_enum->accept_visitor(visitor);
			break;
		case AST::ClassNode::Member::ENUM_VALUE:
			break; // Nothing. Will be visited by enum.
		case AST::ClassNode::Member::GROUP:
			break; // Nothing. Groups are only used by inspector.
		case AST::ClassNode::Member::UNDEFINED:
			break;
	}
}

void ASTWalker::walk_class_children(AST::ClassNode *p_class) {
	for (AST::AnnotationNode *E : p_class->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_class->identifier != nullptr) {
		p_class->identifier->accept_visitor(visitor);
	}
	for (AST::ClassNode::Member &m : p_class->members) {
		walk_class_member(&m);
	}
}

void ASTWalker::walk_dictionary_children(AST::DictionaryNode *p_dictionary) {
	for (AST::DictionaryNode::Pair &element : p_dictionary->elements) {
		if (element.key != nullptr) {
			element.key->accept_visitor(visitor);
		}
		if (element.value != nullptr) {
			element.value->accept_visitor(visitor);
		}
	}
}

void ASTWalker::walk_enum_children(AST::EnumNode *p_enum) {
	if (p_enum->identifier != nullptr) {
		p_enum->identifier->accept_visitor(visitor);
	}
	for (AST::EnumNode::Value &item : p_enum->values) {
		item.identifier->accept_visitor(visitor);
		if (item.custom_value != nullptr) {
			item.custom_value->accept_visitor(visitor);
		}
	}
}

void ASTWalker::walk_for_children(AST::ForNode *p_for) {
	if (p_for->variable != nullptr) {
		p_for->variable->accept_visitor(visitor);
	}
	if (p_for->datatype_specifier) {
		p_for->datatype_specifier->accept_visitor(visitor);
	}
	if (p_for->list != nullptr) {
		p_for->list->accept_visitor(visitor);
	}
	if (p_for->loop != nullptr) {
		p_for->loop->accept_visitor(visitor);
	}
}

void ASTWalker::walk_function_children(AST::FunctionNode *p_function) {
	for (AST::AnnotationNode *E : p_function->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_function->identifier) {
		p_function->identifier->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_function->parameters.size(); i++) {
		p_function->parameters[i]->accept_visitor(visitor);
	}
	if (p_function->rest_parameter) {
		p_function->rest_parameter->accept_visitor(visitor);
	}
	if (p_function->return_type) {
		p_function->return_type->accept_visitor(visitor);
	}
	if (p_function->body != nullptr) {
		p_function->body->accept_visitor(visitor);
	}
}

void ASTWalker::walk_if_children(AST::IfNode *p_if) {
	if (p_if->condition != nullptr) {
		p_if->condition->accept_visitor(visitor);
	}
	if (p_if->true_block != nullptr) {
		p_if->true_block->accept_visitor(visitor);
	}
	if (p_if->false_block != nullptr) {
		p_if->false_block->accept_visitor(visitor);
	}
}

void ASTWalker::walk_lambda_children(AST::LambdaNode *p_lambda) {
	if (p_lambda->function != nullptr) {
		p_lambda->function->accept_visitor(visitor);
	}
}

void ASTWalker::walk_match_children(AST::MatchNode *p_match) {
	if (p_match->test != nullptr) {
		p_match->test->accept_visitor(visitor);
	}
	for (AST::MatchBranchNode *branch : p_match->branches) {
		branch->accept_visitor(visitor);
	}
}

void ASTWalker::walk_match_branch_children(AST::MatchBranchNode *p_match_branch) {
	for (uint32_t i = 0; i < p_match_branch->patterns.size(); i++) {
		p_match_branch->patterns[i]->accept_visitor(visitor);
	}
	if (p_match_branch->block != nullptr) {
		p_match_branch->block->accept_visitor(visitor);
	}
	if (p_match_branch->guard_body != nullptr) {
		p_match_branch->guard_body->accept_visitor(visitor);
	}
}

void ASTWalker::walk_pattern_children(AST::PatternNode *p_pattern) {
	switch (p_pattern->pattern_type) {
		case AST::PatternNode::PT_LITERAL:
			p_pattern->literal->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_BIND:
			p_pattern->bind->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_EXPRESSION:
			p_pattern->expression->accept_visitor(visitor);
			break;
		case AST::PatternNode::PT_ARRAY:
			for (uint32_t i = 0; i < p_pattern->array.size(); i++) {
				p_pattern->array[i]->accept_visitor(visitor);
			}
			break;
		case AST::PatternNode::PT_DICTIONARY:
			for (uint32_t i = 0; i < p_pattern->dictionary.size(); i++) {
				AST::PatternNode::Pair element = p_pattern->dictionary[i];
				if (element.key != nullptr) {
					element.key->accept_visitor(visitor);
					if (element.value_pattern != nullptr) {
						element.value_pattern->accept_visitor(visitor);
					}
				}
			}
			break;
		case AST::PatternNode::PT_WILDCARD:
		case AST::PatternNode::PT_REST:
			break;
	}
}

void ASTWalker::walk_preload_children(AST::PreloadNode *p_preload) {
	if (p_preload->path != nullptr) {
		p_preload->path->accept_visitor(visitor);
	}
}

void ASTWalker::walk_return_children(AST::ReturnNode *p_return) {
	if (p_return->return_value != nullptr) {
		p_return->return_value->accept_visitor(visitor);
	}
}

void ASTWalker::walk_signal_children(AST::SignalNode *p_signal) {
	if (p_signal->identifier != nullptr) {
		p_signal->identifier->accept_visitor(visitor);
	}
	for (AST::ParameterNode *param : p_signal->parameters) {
		param->accept_visitor(visitor);
	}
}

void ASTWalker::walk_subscript_children(AST::SubscriptNode *p_subscript) {
	if (p_subscript->base != nullptr) {
		p_subscript->base->accept_visitor(visitor);
	}
	if (p_subscript->is_attribute) {
		p_subscript->attribute->accept_visitor(visitor);
	} else {
		if (p_subscript->index != nullptr) {
			p_subscript->index->accept_visitor(visitor);
		}
	}
}

void ASTWalker::walk_suite_children(AST::SuiteNode *p_suite) {
	for (AST::Node *stmt : p_suite->statements) {
		visitor->visit_statement(stmt);
	}
}

void ASTWalker::walk_ternary_op_children(AST::TernaryOpNode *p_ternary_op) {
	if (p_ternary_op->true_expr != nullptr) {
		p_ternary_op->true_expr->accept_visitor(visitor);
	}
	if (p_ternary_op->condition != nullptr) {
		p_ternary_op->condition->accept_visitor(visitor);
	}
	if (p_ternary_op->false_expr != nullptr) {
		p_ternary_op->false_expr->accept_visitor(visitor);
	}
}

void ASTWalker::walk_type_children(AST::TypeNode *p_type) {
	for (uint32_t i = 0; i < p_type->type_chain.size(); i++) {
		p_type->type_chain[i]->accept_visitor(visitor);
	}
	for (uint32_t i = 0; i < p_type->container_types.size(); i++) {
		p_type->container_types[i]->accept_visitor(visitor);
	}
}

void ASTWalker::walk_type_test_children(AST::TypeTestNode *p_type_test) {
	if (p_type_test->operand != nullptr) {
		p_type_test->operand->accept_visitor(visitor);
	}
	if (p_type_test->test_type != nullptr) {
		p_type_test->test_type->accept_visitor(visitor);
	}
}

void ASTWalker::walk_unary_op_children(AST::UnaryOpNode *p_unary_op) {
	if (p_unary_op->operand != nullptr) {
		p_unary_op->operand->accept_visitor(visitor);
	}
}

void ASTWalker::walk_variable_children(AST::VariableNode *p_variable) {
	walk_assignable_children(p_variable);
	for (AST::AnnotationNode *E : p_variable->annotations) {
		E->accept_visitor(visitor);
	}
	if (p_variable->getter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->getter->accept_visitor(visitor);
		} else {
			p_variable->getter_pointer->accept_visitor(visitor);
		}
	}
	if (p_variable->setter != nullptr) {
		if (p_variable->property == AST::VariableNode::PROP_INLINE) {
			p_variable->setter->accept_visitor(visitor);
		} else {
			p_variable->setter_pointer->accept_visitor(visitor);
		}
	}
}

void ASTWalker::walk_while_children(AST::WhileNode *p_while) {
	if (p_while->condition != nullptr) {
		p_while->condition->accept_visitor(visitor);
	}
	if (p_while->loop != nullptr) {
		p_while->loop->accept_visitor(visitor);
	}
}
// [End] Children walking.

// Superclasses with children.
void ASTWalker::walk_assignable_children(AST::AssignableNode *p_assignable) {
	p_assignable->identifier->accept_visitor(visitor);
	if (p_assignable->datatype_specifier != nullptr) {
		p_assignable->datatype_specifier->accept_visitor(visitor);
	}
	if (p_assignable->initializer != nullptr) {
		p_assignable->initializer->accept_visitor(visitor);
	}
}

// Dynamic dispatch to walk_X_children.
void ASTWalker::walk_children(AST::Node *p_node) {
	switch (p_node->type) {
			// No children.
		case AST::Node::BREAK:
		case AST::Node::BREAKPOINT:
		case AST::Node::CONTINUE:
		case AST::Node::IDENTIFIER:
		case AST::Node::GET_NODE:
		case AST::Node::LITERAL:
		case AST::Node::PASS:
		case AST::Node::SELF:
			break;
			// Assignable nodes without children.
		case AST::Node::PARAMETER:
		case AST::Node::CONSTANT:
			walk_assignable_children(reinterpret_cast<AST::AssignableNode *>(p_node));
			break;

		// Basic case, each `TYPE` calls `walk_TYPE_children`.
		case AST::Node::ANNOTATION:
			walk_annotation_children(reinterpret_cast<AST::AnnotationNode *>(p_node));
			break;
		case AST::Node::ARRAY:
			walk_array_children(reinterpret_cast<AST::ArrayNode *>(p_node));
			break;
		case AST::Node::ASSERT:
			walk_assert_children(reinterpret_cast<AST::AssertNode *>(p_node));
			break;
		case AST::Node::ASSIGNMENT:
			walk_assignment_children(reinterpret_cast<AST::AssignmentNode *>(p_node));
			break;
		case AST::Node::AWAIT:
			walk_await_children(reinterpret_cast<AST::AwaitNode *>(p_node));
			break;
		case AST::Node::BINARY_OPERATOR:
			walk_binary_op_children(reinterpret_cast<AST::BinaryOpNode *>(p_node));
			break;
		case AST::Node::CALL:
			walk_call_children(reinterpret_cast<AST::CallNode *>(p_node));
			break;
		case AST::Node::CAST:
			walk_cast_children(reinterpret_cast<AST::CastNode *>(p_node));
			break;
		case AST::Node::CLASS:
			walk_class_children(reinterpret_cast<AST::ClassNode *>(p_node));
			break;
		case AST::Node::DICTIONARY:
			walk_dictionary_children(reinterpret_cast<AST::DictionaryNode *>(p_node));
			break;
		case AST::Node::ENUM:
			walk_enum_children(reinterpret_cast<AST::EnumNode *>(p_node));
			break;
		case AST::Node::FOR:
			walk_for_children(reinterpret_cast<AST::ForNode *>(p_node));
			break;
		case AST::Node::FUNCTION:
			walk_function_children(reinterpret_cast<AST::FunctionNode *>(p_node));
			break;
		case AST::Node::IF:
			walk_if_children(reinterpret_cast<AST::IfNode *>(p_node));
			break;
		case AST::Node::LAMBDA:
			walk_lambda_children(reinterpret_cast<AST::LambdaNode *>(p_node));
			break;
		case AST::Node::MATCH:
			walk_match_children(reinterpret_cast<AST::MatchNode *>(p_node));
			break;
		case AST::Node::MATCH_BRANCH:
			walk_match_branch_children(reinterpret_cast<AST::MatchBranchNode *>(p_node));
			break;
		case AST::Node::PATTERN:
			walk_pattern_children(reinterpret_cast<AST::PatternNode *>(p_node));
			break;
		case AST::Node::PRELOAD:
			walk_preload_children(reinterpret_cast<AST::PreloadNode *>(p_node));
			break;
		case AST::Node::RETURN:
			walk_return_children(reinterpret_cast<AST::ReturnNode *>(p_node));
			break;
		case AST::Node::SIGNAL:
			walk_signal_children(reinterpret_cast<AST::SignalNode *>(p_node));
			break;
		case AST::Node::SUBSCRIPT:
			walk_subscript_children(reinterpret_cast<AST::SubscriptNode *>(p_node));
			break;
		case AST::Node::SUITE:
			walk_suite_children(reinterpret_cast<AST::SuiteNode *>(p_node));
			break;
		case AST::Node::TERNARY_OPERATOR:
			walk_ternary_op_children(reinterpret_cast<AST::TernaryOpNode *>(p_node));
			break;
		case AST::Node::TYPE:
			walk_type_children(reinterpret_cast<AST::TypeNode *>(p_node));
			break;
		case AST::Node::TYPE_TEST:
			walk_type_test_children(reinterpret_cast<AST::TypeTestNode *>(p_node));
			break;
		case AST::Node::UNARY_OPERATOR:
			walk_unary_op_children(reinterpret_cast<AST::UnaryOpNode *>(p_node));
			break;
		case AST::Node::VARIABLE:
			walk_variable_children(reinterpret_cast<AST::VariableNode *>(p_node));
			break;
		case AST::Node::WHILE:
			walk_while_children(reinterpret_cast<AST::WhileNode *>(p_node));
			break;
		case AST::Node::NONE:
		default:
			print_error("There be dragons");
	}
}

// Climb to superclasses.
void ASTWalker::climb_to_assignable(AST::AssignableNode *p_assignable) {
	climb_to_node(p_assignable);
	visitor->visit_assignable(p_assignable);
}

void ASTWalker::climb_to_expression(AST::ExpressionNode *p_expression) {
	climb_to_node(p_expression);
	visitor->visit_expression(p_expression);
}

void ASTWalker::climb_to_node(AST::Node *p_node) {
	visitor->visit_node(p_node);
}

// Entry point for climbing.
void ASTWalker::climb_inheritance(AST::AssignableNode *p_assignable) {
	climb_to_assignable(p_assignable);
}

void ASTWalker::climb_inheritance(AST::ExpressionNode *p_expression) {
	climb_to_expression(p_expression);
}

void ASTWalker::climb_inheritance(AST::Node *p_node) {
	climb_to_node(p_node);
}
