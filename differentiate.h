#ifndef DIFFERENTIATE_H
#define DIFFERENTIATE_H

#include "difflib.h"

TreeNode_t *DiffPLUS(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffMINUS(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffMUL(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffDIV(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffPOW(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffSIN(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffCOS(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffLN(TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *DiffKALINICH(TreeNode_t *node, int32_t ind_diff_var);


#endif