#ifndef DSL_H
#define DSL_H

#define _DL DiffNode(node->left, ind_diff_var)
#define _DR DiffNode(node->right, ind_diff_var)
#define _CL CopyNodes(node->left)
#define _CR CopyNodes(node->right)
#define _ADD(l_node, r_node) CreateNodeLR(IND_PLUS, OP_T, l_node, r_node)
#define _MUL(l_node, r_node) CreateNodeLR(IND_MULTIPLY, OP_T, l_node, r_node)
#define _MINUS(l_node, r_node) CreateNodeLR(IND_MINUS, OP_T, l_node, r_node)
#define _DIV(l_node, r_node) CreateNodeLR(IND_DIVIDE, OP_T, l_node, r_node)
#define _POW(l_node, r_node) CreateNodeLR(IND_POW, OP_T, l_node, r_node)
#define _SIN(l_node) CreateNodeLR(IND_SIN, OP_T, l_node, NULL)
#define _COS(l_node) CreateNodeLR(IND_COS, OP_T, l_node, NULL)
#define _LN(l_node) CreateNodeLR(IND_LN, OP_T, l_node, NULL)
#define _KALIN(l_node) CreateNodeLR(IND_KALINICH, OP_T, l_node, NULL)

#endif