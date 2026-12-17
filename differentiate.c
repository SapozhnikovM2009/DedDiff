#include "difflib.h"
#include "DSL.h"
#include "differentiate.h"
#include <stdint.h>


TreeNode_t *DiffPLUS(const TreeNode_t *node, int32_t ind_diff_var) {
    return _ADD(_DL, _DR);
}

TreeNode_t *DiffMINUS(const TreeNode_t *node, int32_t ind_diff_var) {
    return _MINUS(_DL, _DR);
}

TreeNode_t *DiffMUL(const TreeNode_t *node, int32_t ind_diff_var) {
    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
}

TreeNode_t *DiffDIV(const TreeNode_t *node, int32_t ind_diff_var) {
    return _DIV(_MINUS(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, CreateNode(2, NUM_T)));
}

TreeNode_t *DiffPOW(const TreeNode_t *node, int32_t ind_diff_var) {
    var_found find_var_l = FindVar(node->left, ind_diff_var);
    var_found find_var_r = FindVar(node->right, ind_diff_var);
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

TreeNode_t *DiffSIN(const TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_COS(_CL), _DL);
}

TreeNode_t *DiffCOS(const TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_SIN(_CL), _MUL(CreateNode(-1, NUM_T), _DL));
}

TreeNode_t *DiffLN(const TreeNode_t *node, int32_t ind_diff_var) {
    return _MUL(_DIV(CreateNode(1, NUM_T), _CL), _DL);
}

TreeNode_t *DiffKALINICH(const TreeNode_t *node, int32_t ind_diff_var) {
    (void)node;
    ind_diff_var = ind_diff_var;
    return _KALIN(CreateNode(0, NUM_T));
}
