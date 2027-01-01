/**************************************************************************/
/*  gdscript_ast_utils.cpp                                                */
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

#ifdef DEBUG_ENABLED

#include "gdscript_ast_utils.h"

namespace AST = GDScriptAST;

namespace GDScriptASTUtils {

StringName node_type_as_string(const AST::Node *p_node) {
	switch (p_node->type) {
		case AST::Node::NONE:
			return "None";
		case AST::Node::ANNOTATION:
			return "Annotation";
		case AST::Node::ARRAY:
			return "Array";
		case AST::Node::ASSERT:
			return "Assert";
		case AST::Node::ASSIGNMENT:
			return "Assignment";
		case AST::Node::AWAIT:
			return "Await";
		case AST::Node::BINARY_OPERATOR:
			return "BinaryOperator";
		case AST::Node::BREAK:
			return "Break";
		case AST::Node::BREAKPOINT:
			return "Breakpoint";
		case AST::Node::CALL:
			return "Call";
		case AST::Node::CAST:
			return "Cast";
		case AST::Node::CLASS:
			return "Class";
		case AST::Node::CONSTANT:
			return "Constant";
		case AST::Node::CONTINUE:
			return "Continue";
		case AST::Node::DICTIONARY:
			return "Dictionary";
		case AST::Node::ENUM:
			return "Enum";
		case AST::Node::FOR:
			return "For";
		case AST::Node::FUNCTION:
			return "Function";
		case AST::Node::GET_NODE:
			return "GetNode";
		case AST::Node::IDENTIFIER:
			return "Identifier";
		case AST::Node::IF:
			return "If";
		case AST::Node::LAMBDA:
			return "Lambda";
		case AST::Node::LITERAL:
			return "Literal";
		case AST::Node::MATCH:
			return "Match";
		case AST::Node::MATCH_BRANCH:
			return "MatchBranch";
		case AST::Node::PARAMETER:
			return "Parameter";
		case AST::Node::PASS:
			return "Pass";
		case AST::Node::PATTERN:
			return "Pattern";
		case AST::Node::PRELOAD:
			return "Preload";
		case AST::Node::RETURN:
			return "Return";
		case AST::Node::SELF:
			return "Self";
		case AST::Node::SIGNAL:
			return "Signal";
		case AST::Node::SUBSCRIPT:
			return "Subscript";
		case AST::Node::SUITE:
			return "Suite";
		case AST::Node::TERNARY_OPERATOR:
			return "TernaryOperator";
		case AST::Node::TYPE:
			return "Type";
		case AST::Node::TYPE_TEST:
			return "TypeTest";
		case AST::Node::UNARY_OPERATOR:
			return "UnaryOperator";
		case AST::Node::VARIABLE:
			return "Variable";
		case AST::Node::WHILE:
			return "While";
		default:
			return "Should Not Be Reached.";
	}
}

StringName node_ptr_as_string(const AST::Node *p_node) {
	return vformat("0x%ux", reinterpret_cast<uintptr_t>(p_node));
}

}; //namespace GDScriptASTUtils
#endif // DEBUG_ENABLED
