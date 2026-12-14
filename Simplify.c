#include "Simplify.h"
#include "difflib.h"
#include <stdlib.h>



int32_t SimplifyConst(TreeNode_t *node){
    
    if (node->left == NULL && node->right == NULL) return 0;
    int32_t ret_val = 0;
    if (FindVar(node->left) == NOT_FOUND) {
        if (node->left != NULL && node->left->arg.arg_type != NUM_T) {
            TreeNode_t *l_node = CalculateNode(node->left);
            if (l_node == NULL) return ERROR_OUTPUT;
            node->left = l_node;
            ret_val++;
        }
    }
    else {
        int32_t check_ret_val = SimplifyConst(node->left);
        if (check_ret_val == ERROR_OUTPUT) return ERROR_OUTPUT;
        ret_val += check_ret_val;
    }
    if (FindVar(node->right) == NOT_FOUND) {
        if (node->right != NULL && node->right->arg.arg_type != NUM_T) {
            TreeNode_t *r_node = CalculateNode(node->right);
            if (r_node == NULL) return ERROR_OUTPUT;
            node->right = r_node;
            ret_val++;
        }
    }
    else {
        int32_t check_ret_val = SimplifyConst(node->right);
        if (check_ret_val == ERROR_OUTPUT) return ERROR_OUTPUT;
        ret_val += check_ret_val;
    }

    return ret_val;
}

int32_t SimplMUL(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    //DumpNode(*node);
    if (((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0) || ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 0)) {
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = 0;
        return SIMPLIFIED;
    }
    else if ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 1) {
        DestroyNode((*node)->left);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->right;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->right;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->right;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 1) {
        DestroyNode((*node)->right);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->left;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->left;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->left;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    return NOT_SIMPLIFIED;
}

int32_t SimplDIV(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    if ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 0 && ((*node)->right->arg.arg_type != NUM_T || (*node)->right->arg.value != 0)) {
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = 0;
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 1) {
        DestroyNode((*node)->right);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->left;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->left;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->left;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == VAR_T && (*node)->left->arg.arg_type == VAR_T && (*node)->right->arg.value == (*node)->left->arg.value) {
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = 1;
        return SIMPLIFIED;
    }
    return NOT_SIMPLIFIED;
}

int32_t SimplPOW(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    //DumpNode(*node);
    if (((*node)->left->arg.arg_type == NUM_T && ((*node)->left->arg.value == 0 || ((*node)->left->arg.value == 1)))) {
        double save_val = (*node)->left->arg.value;
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = save_val;
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0) {
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = 1;
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 1) {
        DestroyNode((*node)->right);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->left;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->left;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->left;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    return NOT_SIMPLIFIED;
}

int32_t SimplPLUS(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    if ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 0) {
        DestroyNode((*node)->left);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->right;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->right;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->right;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0) {
        DestroyNode((*node)->right);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->left;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->left;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->left;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    return NOT_SIMPLIFIED;
}

int32_t SimplMINUS(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0) {
        DestroyNode((*node)->right);
        TreeNode_t *save_ptr = (*node);
        if ((*parent) == NULL) {
            (*tree)->root = (*node)->left;
            (*node) = (*tree)->root;
        }
        else {
            if ((*parent)->right == (*node)) {
                (*parent)->right = (*node)->left;
                (*node) = (*parent)->right;
            }
            else {
                (*parent)->left = (*node)->left;
                (*node) = (*parent)->left;
            }
        }
        free(save_ptr);
        return SIMPLIFIED;
    }
    return NOT_SIMPLIFIED;
}

int32_t SimplKALINICH(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    *parent = *parent;
    *tree = *tree;
    if ((*node)->arg.value != 0 || (*node)->arg.arg_type != NUM_T) {
        (*node)->arg.value = 0;
        (*node)->arg.arg_type = NUM_T;
        return SIMPLIFIED;
    }
    else {
        return NOT_SIMPLIFIED;
    }
}
