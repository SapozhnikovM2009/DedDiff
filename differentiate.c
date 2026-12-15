#include "difflib.h"
#include "DSL.h"
#include "differentiate.h"
#include <stdint.h>


TreeNode_t *DiffPLUS(TreeNode_t *node, int32_t ind_diff_var) {
    return _ADD(_DL, _DR);
}

TreeNode_t *DiffMINUS(TreeNode_t *node, int32_t ind_diff_var) {
    return _MINUS(_DL, _DR);
}

TreeNode_t *DiffMUL(TreeNode_t *node, int32_t ind_diff_var) {
    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
}

TreeNode_t *DiffDIV(TreeNode_t *node, int32_t ind_diff_var) {
    return _DIV(_MINUS(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, CreateNode(2, NUM_T)));
}

TreeNode_t *DiffPOW(TreeNode_t *node, int32_t ind_diff_var) {
    int32_t find_var_l = FindVar(node->left);
    int32_t find_var_r = FindVar(node->right);
    if (find_var_l == NOT_FOUND && find_var_r == NOT_FOUND) {
        return CreateNode(0, NUM_T);
    }
    else if (find_var_l == FOUND && find_var_r == NOT_FOUND) {
        return _MUL(_MUL(_CR, _POW(_CL, _MINUS(_CR, CreateNode(1, NUM_T)))), _DL);
    }
    else if (find_var_l == NOT_FOUND && find_var_r == FOUND) {
        return _MUL(_POW(_CL, _CR), _LN(_CL));
    }
    else {
        return _MUL(_POW(_CL, _CR), _ADD(_DIV(_MUL(_CR, _DL), _CL), _MUL(_DR, _LN(_CL))));
    }
}

TreeNode_t *DiffSIN(TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_COS(_CL), _DL);
}

TreeNode_t *DiffCOS(TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_SIN(_CL), _MUL(CreateNode(-1, NUM_T), _DL));
}

TreeNode_t *DiffLN(TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_DIV(CreateNode(1, NUM_T), _CL), _DL);
}

TreeNode_t *DiffKALINICH(TreeNode_t *node, int32_t ind_diff_var) {
    node = node;
    ind_diff_var = ind_diff_var;
    return _KALIN(CreateNode(0, NUM_T));
}
