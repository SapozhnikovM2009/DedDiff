#include "Simplify.h"
#include "difflib.h"
#include <stdlib.h>
#include <assert.h>

extern const operator_t operators_data[];



int32_t SimplifyNeutElem(TreeNode_t *node, TreeNode_t *parent, Tree *tree) {
    int32_t ret_val = 0;
    if (node->arg.arg_type == OP_T) {
        if (operators_data[(int)node->arg.value].SimplFunc != NULL) {
            ret_val += operators_data[(int)node->arg.value].SimplFunc(&node, &parent, &tree);
        }
    }
    if (node != NULL && node->left != NULL) {
        ret_val += SimplifyNeutElem(node->left, node, tree);
    }
    if (node != NULL && node->right != NULL) {
        ret_val += SimplifyNeutElem(node->right, node, tree);
    }
    return ret_val;
}

int32_t VerifyNode(TreeNode_t *node) {
    if (node == NULL) {
        return NORMAL_OUTPUT;
    }
    else if (node->arg.arg_type == OP_T) {
        if (node->arg.value >= OPERATORS_AMOUNT || node->arg.value < 0 || (int)node->arg.value != node->arg.value) {
            fprintf(stderr, "VerifyNode: operator's id is wrong: %lg\n", node->arg.value);
            DumpNode(node);
            return ERROR_OUTPUT;
        }
        else if (operators_data[(int)node->arg.value].op_num == 2 && (node->left == NULL || node->right == NULL)) {
            fprintf(stderr, "VerifyNode: operator must have 2 args\n");
            DumpNode(node);
            return ERROR_OUTPUT;
        } 
        else if (operators_data[(int)node->arg.value].op_num == 1 && ((node->left == NULL && node->right == NULL) || (node->left != NULL && node->right != NULL))) {
            fprintf(stderr, "VerifyNode: operator must have 1 arg\n");
            DumpNode(node);
            return ERROR_OUTPUT;          
        }
        else if (VerifyNode(node->left) == NORMAL_OUTPUT && VerifyNode(node->right) == NORMAL_OUTPUT){
            return NORMAL_OUTPUT;
        }
        else {
            return ERROR_OUTPUT;
        }
    }
    else {
        if (node->right != NULL || node->left != NULL) {
            fprintf(stderr, "VerifyNode: not operator mustn't have args\n");
            DumpNode(node);
            return ERROR_OUTPUT;
        }
        else {
            return NORMAL_OUTPUT;
        }
    }
}

int32_t SimplifyHead(Tree *tree) {
    assert(tree != NULL);

    if (tree->root->left == NULL && tree->root->right == NULL) {
        return 0;
    }
    else {
        if (tree->root->left != NULL && tree->root->left->arg.arg_type == NUM_T) {
            if (operators_data[(int)tree->root->arg.value].op_num == 1) {
                TreeNode_t *new_node = CalculateNode(tree->root);
                if (new_node == NULL) {
                    return ERROR_OUTPUT;
                }
                tree->root = new_node;
                return 1;
            }
            else {
                if (tree->root->right != NULL && tree->root->right->arg.arg_type == NUM_T) {
                    TreeNode_t *new_node = CalculateNode(tree->root);
                    if (new_node == NULL) {
                        return ERROR_OUTPUT;
                    }
                    tree->root = new_node;
                    return 1;
                }
                else if (tree->root->right != NULL && tree->root->right->arg.arg_type != NUM_T) {
                    return 0;
                }
                else {
                    fprintf(stderr, "OP node must have 2 daughters\n");
                    DumpNode(tree->root);
                    return ERROR_OUTPUT;
                }
            }
        }
        else if (tree->root->left != NULL && tree->root->left->arg.arg_type != NUM_T) {
            return 0;
        }
        else {
            fprintf(stderr, "OP node must have at least 1 daughter (if one it must be left)\n");
            DumpNode(tree->root);
            return ERROR_OUTPUT;
        }
    }
}

int32_t SimplifyExp(Tree *tree) {
    int32_t simplify_neut = 1;
    int32_t simplify_const = 1;
    int32_t simplify_const_head = 1;
    //TreeGDToNewFile(tree->root);
    while (simplify_neut != 0 || simplify_const != 0 || simplify_const_head != 0) {
        simplify_const = SimplifyConst(tree->root);
        if (simplify_const == ERROR_OUTPUT) {
            fprintf(stderr, "SimplifyExp: SimplifyConst: trying to simplify wrong exp\n");
            return ERROR_OUTPUT;
        }
        simplify_const_head = SimplifyHead(tree);
        if (simplify_const_head == ERROR_OUTPUT) {
            fprintf(stderr, "SimplifyExp: SimplifyHead: trying to simplify wrong exp\n");
            return ERROR_OUTPUT;
        }
        simplify_neut = SimplifyNeutElem(tree->root, NULL, tree);
        if (simplify_neut == ERROR_OUTPUT) return ERROR_OUTPUT;
    }
    return NORMAL_OUTPUT;
}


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
