#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include <stdint.h>
#include "difflib.h"

int32_t SimplifyExp(Tree *tree);

int32_t SimplifyConst(TreeNode_t *node);
int32_t VerifyNode(TreeNode_t *node);
int32_t SimplifyNeutElem(TreeNode_t *node, TreeNode_t *parent, Tree *tree);


int32_t SimplifyConst(TreeNode_t *node);

int32_t SimplMUL(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
int32_t SimplDIV(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
int32_t SimplPOW(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
int32_t SimplPLUS(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
int32_t SimplMINUS(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
int32_t SimplKALINICH(TreeNode_t **node, TreeNode_t **parent, Tree **tree);

#endif