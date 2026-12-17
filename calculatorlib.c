#include <stdio.h>
#include "calculatorlib.h"
#include "colors.h"
#include "assert.h"
#include "difflib.h"
#include <string.h>
#include <stdlib.h>

//int -> TreeNode_t *
extern const variable_t variables_data[];

const char *s = NULL;
int p = 0;

void SyntaxError(int p, char *err_mes) {
    fprintf(stderr, "Syntax error: %s\n", err_mes);
    fprintf(stderr, "%s\n", s);
    for (int i = 0; i < p; i++) {
        fprintf(stderr, " ");
    }
    fprintf(stderr, BOLD RED "^\n" BLACK);
}

TreeNode_t *GetG(const char *str){
    
    s = str;
    p = 0;

    TreeNode_t *get_node = GetE();
    if (s[p] != '\0') {
        SyntaxError(p, "expected '\\0'");
        DestroyNode(get_node);
        return NULL;
    }
    p++;
    return get_node;
}

TreeNode_t *GetN() {
    int val = 0;
    int save_p = p;
    while ('0' <= s[p] && s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }
    if (save_p == p) {
        SyntaxError(p, "expected number");
        return NULL;
    }
    return CreateNode(val, NUM_T);
}

TreeNode_t *GetE() {
    TreeNode_t *main_node = GetT();
    while (s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        TreeNode_t *get_node = GetT();
        if (op == '+') {
            TreeNode_t *new_node = CreateNodeLR(IND_PLUS, OP_T, main_node, get_node);
            main_node = new_node;
        }
        else {
            TreeNode_t *new_node = CreateNodeLR(IND_MINUS, OP_T, main_node, get_node);
            main_node = new_node;
        }
    }
    return main_node;
}

TreeNode_t *GetT() {
    TreeNode_t *main_node = GetS();
    while (s[p] == '*' || s[p] == '/') {
        int op = s[p];
        //int save_p = p;
        p++;
        TreeNode_t *get_node = GetS();
        if (op == '*') {
            TreeNode_t *new_node = CreateNodeLR(IND_MULTIPLY, OP_T, main_node, get_node);
            main_node = new_node;
        }
        else {
            TreeNode_t *new_node = CreateNodeLR(IND_DIVIDE, OP_T, main_node, get_node);
            main_node = new_node;
        }
    }
    return main_node;
}

TreeNode_t *GetP() {
    if (s[p] == '(') {
        p++;
        TreeNode_t *val_node = GetE();
        if (s[p] != ')') {
            SyntaxError(p, "expected )");
            DestroyNode(val_node);
            return NULL;
        }
        //assert(s[p] == ')');
        p++;
        return val_node;
    }
    else if ('0' <= s[p] && s[p] <= '9') {
        return GetN();
    }
    else if (('a' <= s[p] && s[p] <= 'z') || ('A' <= s[p] && s[p] <= 'Z')) {
        return GetV();
    }
    else {
        SyntaxError(p, "expected (exp) || num || var");
        return NULL;
    }
}

TreeNode_t *GetV() {
    char *var = NULL;
    int offset = 0;
    sscanf(s + p, "%m[A-Za-z]%n", &var, &offset);
    p += offset;
    for (int i = 0; i < VARIABLES_AMOUNT; i++) {
        if (strcmp(var, variables_data[i].var_name) == 0) {
            free(var);
            return CreateNode(i, VAR_T);
        }
    }
    SyntaxError(p - offset, "unknown var");
    free(var);
    return NULL;
}

TreeNode_t *GetS() {
    TreeNode_t *main_node = GetP();
    int flag = 0;
    TreeNode_t *curr_node = main_node;
    while (s[p] == '^') {
        p++;
        TreeNode_t *get_node = GetP();
        if (flag == 0) {
            main_node = CreateNodeLR(IND_POW, OP_T, curr_node, get_node);
            curr_node = main_node;
            flag = 1;
        }
        else {
            TreeNode_t *new_node = CreateNodeLR(IND_POW, OP_T, curr_node->right, get_node);
            curr_node->right = new_node;
            curr_node = curr_node->right;
        }
    }
    SaveGraphicDump(main_node);
    return main_node;
}
