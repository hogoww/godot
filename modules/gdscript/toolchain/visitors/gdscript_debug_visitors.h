/**************************************************************************/
/*  gdscript_debug_visitors.h                                             */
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
#include "gdscript_base_visitors.h"

// Basic dump, usable with bugged tree.
class TreeDumpVisitor : public HierarchicalWalkerConstVisitor {
	int indent_level = 0;
	String indent;

	void build_indent();
	void increase_indent();
	void decrease_indent();
	void dump_node(const GDScriptAST::Node *p_node, const StringName name = "") const;
	virtual void visit_node(const GDScriptAST::Node *p_node) override;
	virtual void visit_identifier(const GDScriptAST::IdentifierNode *p_identifier) override;
};

class BasicStatsVisitor : public HierarchicalWalkerConstVisitor {
public:
	unsigned int node_count = 0;
	unsigned int expression_count = 0;
	virtual void visit_node(const GDScriptAST::Node *p_node) override {
		node_count++;
		HierarchicalWalkerConstVisitor::visit_node(p_node);
	}
	virtual void visit_expression(const GDScriptAST::ExpressionNode *p_expression) override {
		expression_count++;
	}

	void general_report_stats() {
		print_line(vformat("This AST has %d nodes, and %d expressions", node_count, expression_count));
	}
};

// Could do better, but a simple scheme is good enough for such a tool.
class UnusedAllocatedNodeFinder : public HierarchicalWalkerConstVisitor {
	Vector<const GDScriptAST::Node *> tree_nodes;
	Vector<const GDScriptAST::Node *> list_nodes;
	Vector<const GDScriptAST::Node *> unused_allocated_nodes;

	virtual void visit_node(const GDScriptAST::Node *p_node) override {
		HierarchicalWalkerConstVisitor::visit_node(p_node);
		tree_nodes.push_back(p_node);
	}

	void accumulate_nodes_in_tree(const GDScriptAST::Node *p_root_of_tree) {
		tree_nodes.reserve_exact(list_nodes.size());
		visit_tree(p_root_of_tree);
	}

	void accumulate_nodes_in_list(const GDScriptAST::Node *p_head_of_list) {
		const GDScriptAST::Node *iter = p_head_of_list;
		while (iter != nullptr) {
			list_nodes.push_back(iter);
			iter = iter->next;
		}
	}

	void find_unused_nodes() {
		for (const GDScriptAST::Node *iter_node : list_nodes) {
			if (!tree_nodes.has(iter_node)) {
				unused_allocated_nodes.push_back(iter_node);
			}
		}
	}

	void clear() {
		list_nodes.clear();
		tree_nodes.clear();
		unused_allocated_nodes.clear();
	}

	// Redefine to hide this is a visitor underneath.
	virtual void visit_tree(const GDScriptAST::Node *p_node) { BaseConstVisitor::visit_tree(p_node); }

public:
	void check(const GDScriptAST::Node *p_root_of_tree, const GDScriptAST::Node *p_head_of_list) {
		clear();
		accumulate_nodes_in_list(p_head_of_list);
		accumulate_nodes_in_tree(p_root_of_tree);
		find_unused_nodes();
	}

	void report_unused_nodes() const {
		if (unused_allocated_nodes.size() == 0) {
			return;
		}
		print_line(vformat("%d/%d nodes were unused.", unused_allocated_nodes.size(), list_nodes.size()));
		for (uint i = 0; i < unused_allocated_nodes.size(); i++) {
			// Prints the node's subtree, to see if it has references to other nodes, for context.
			print_line(vformat("[%d/%d].", i + 1, unused_allocated_nodes.size()));
			TreeDumpVisitor printer;
			printer.visit_tree(unused_allocated_nodes[i]);
		}
	}
};
