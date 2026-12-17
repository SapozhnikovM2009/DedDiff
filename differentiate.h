#ifndef DIFFERENTIATE_H
#define DIFFERENTIATE_H

#include "difflib.h"

TreeNode_t *DiffPLUS(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffMINUS(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffMUL(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffDIV(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffPOW(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffSIN(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffCOS(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffLN(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffKALINICH(const TreeNode_t *node, int32_t ind_diff_var);


#endif