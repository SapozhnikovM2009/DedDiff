#include "oneginlib.h"
#include "difflib.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>
#include <math.h>

const operator_t operators_data[OPERATORS_AMOUNT] = {
    {0, '+', 2},
    {1, '-', 2},
    {2, '/', 2},
    {3, '*', 2}
};

const variable_t variables_data[VARIABLES_AMOUNT] = {
    {6, 'x'}
};

int CountStringsAndSetEnds(char* str, int size)
{
    int count_strings = 1;
    int node_val_open = 0;
    for (int i = 0;i < size;i++) {
        if (str[i] == '(' || str[i] == ')') {
            if (i == size - 1 || str[i + 1] != ' ') {
                fprintf(stderr, "Wrong akinator tree input format\n");
                return ERROR_OUTPUT;
            }
            else {
                count_strings++;
                str[i + 1] = '\0';
            }
        }
        if (str[i] == '"' && node_val_open == 0) {
            node_val_open = 1;
        }
        else {
            if (str[i] == '"' && node_val_open == 1) {
                if (i == size - 1 || str[i + 1] != ' ') {
                    fprintf(stderr, "Wrong akinator tree input format\n");
                    return ERROR_OUTPUT;
                }
                else {
                    count_strings++;
                    str[i + 1] = '\0';
                }
                node_val_open = 0;
            }
        }
    }
    return count_strings;
}

void SplitStrings(char** data, char* onegin, int size_onegin)
{
    data[0] = onegin;
    int j = 1;
    for (int i = 0;i < size_onegin - 1;i++)
    {
        if (onegin[i] == '\0')
        {
            data[j] = &onegin[i] + 1;
            j++;
        }
    }
}


TreeNode_t *CreateNode(node_arg arg) {
    TreeNode_t *nodep = calloc(1, sizeof(TreeNode_t));
    if (nodep == NULL) {
        fprintf(stderr, "Can't create node\n");
        return NULL;
    }
    nodep->arg = arg;
    return nodep;
}

void SetRoot(Tree *tree, TreeNode_t *node) {
    tree->root = node;
}


void DumpNode(TreeNode_t *node) {
    for (int i = 0; i < 30; i++) printf("-");
    if (node == NULL) {
        printf("\n");
        printf("You printed NULL node\n");
        for (int i = 0; i < 30; i++) printf("-");
        printf("\n");
        return;
    }
    printf("\n");
    printf("Node:\n");
    printf("Address: %p\n", node);
    printf("Value: %lg\n", node->arg.value);
    printf("Left: %p\n", node->left);
    printf("Right: %p\n", node->right);
    for (int i = 0; i < 30; i++) printf("-");
    printf("\n");
}

static void DestroyNode(TreeNode_t *node) {
    if (node == NULL) return;
    DestroyNode(node->left);
    DestroyNode(node->right);

    free(node);
}

void DestroyTree(Tree *tree) {
    DestroyNode(tree->root);
}


void LinkLeft(TreeNode_t *node, TreeNode_t *l_node) {
    if (node->left != NULL) {
        fprintf(stderr, "You are trying to clay Node to Node, that already have left Node\n");
        return;
    }
    node->left = l_node;
}

TreeNode_t *UnlinckLeft(TreeNode_t *node) {
    if (node->left == NULL) {
        fprintf(stderr, "You are trying to unclay left Node from Node, that already haven't left Node\n");
        return NULL;
    }
    TreeNode_t *deleting_node = node->left;
    node->left = NULL;
    return deleting_node;
}

TreeNode_t *UnlinckRight(TreeNode_t *node) {
    if (node->right == NULL) {
        fprintf(stderr, "You are trying to unclay left Node from Node, that already haven't right Node\n");
        return NULL;
    }
    TreeNode_t *deleting_node = node->right;
    node->right = NULL;
    return deleting_node;
}

void LinkRight(TreeNode_t *node, TreeNode_t *r_node) {
    if (node->right != NULL) {
        fprintf(stderr, "You are trying to clay Node to Node, that already have right Node\n");
        return;
    }
    node->right = r_node;
}

static void GraphicInfoDump(TreeNode_t *node, FILE* out_file, uint32_t depth, uint32_t number) {
    if (node->arg.arg_type == OP_T) {
        fprintf(out_file, "\t%d[shape = record, fillcolor = \"violet\", color = \"black\", style = \"filled, rounded\", ", number);
        fprintf(out_file, "label = \" {type : OP | value : %c | {address : %p} | {left : %p | right : %p}}\"];\n", operators_data[(int)node->arg.value].op_sym, node, node->left, node->right);
    }
    if (node->arg.arg_type == NUM_T) {
        fprintf(out_file, "\t%d[shape = record, fillcolor = \"orange\", color = \"black\", style = \"filled, rounded\", ", number);
        fprintf(out_file, "label = \" {type : NUM | value : %lg | {address : %p} | {left : %p | right : %p}}\"];\n", node->arg.value, node, node->left, node->right);
    }
    if (node->arg.arg_type == VAR_T) {
        fprintf(out_file, "\t%d[shape = record, fillcolor = \"lightblue\", color = \"black\", style = \"filled, rounded\", ", number);
        fprintf(out_file, "label = \" {type : VAR | value : %c | {address : %p} | {left : %p | right : %p}}\"];\n", variables_data[(int)node->arg.value].var_sym, node, node->left, node->right);
    }
    if (node->left != NULL) {
        fprintf(out_file, "\t%d->%d;\n", number, 2 * number + 1);
        GraphicInfoDump(node->left, out_file, depth + 1, 2 * number + 1);
    }
    if (node->right != NULL) {
        fprintf(out_file, "\t%d->%d;\n", number, 2 * number + 2);
        GraphicInfoDump(node->right, out_file, depth + 1, 2 * number + 2);
    }

    fprintf(out_file, "\t{rank = same; %d; a%d}\n", number, depth);
}

void NodeGraphicDump(TreeNode_t *node, const char *file_name) {
    FILE* out_file = fopen(file_name, "w");
    if (out_file == NULL)
    {
        fprintf(stderr, "Can't open file %s\n", file_name);
        return;
    }
    fprintf(out_file, "digraph structs\n");
    fprintf(out_file, "{\n");
    fprintf(out_file, "\trankdir = UD;\n");
    fprintf(out_file, "\t");

    int32_t depth = -1;
    GetSubTreeDepth(node, 0, &depth);
    printf("%d", depth);
    for (int i = 0; i < depth + 1; i++) {
        fprintf(out_file, "\ta%d[fillcolor = transparent, color = transparent, label = \"\"]\n", i);
    }
    fprintf(out_file, "\t");
    for (int i = 0; i < depth; i++) {
        fprintf(out_file, "a%d->", i);
    }
    fprintf(out_file, "a%d[color = transparent];\n", depth);
    GraphicInfoDump(node, out_file, 0, 0);

    fprintf(out_file, "\n}\n");
    fclose(out_file);
}



void GetSubTreeDepth(TreeNode_t *node, int32_t depth, int32_t* max_depth) {
    if (depth > *max_depth) *max_depth = depth;
    if (node->left != NULL) {
        GetSubTreeDepth(node->left, depth + 1, max_depth);
    }
    if (node->right != NULL) {
        GetSubTreeDepth(node->right, depth + 1, max_depth);
    }
}


void TreeGDToNewFile(TreeNode_t *node) {
    char dot_file_name[FILE_NAME_LENGTH] = {};
    time_t now = time(NULL);
    
    SetDOTFileName(dot_file_name, now);
    
    FILE* svg_out_file = fopen(dot_file_name, "w");
    if (svg_out_file == NULL) {
        fprintf(stderr, "Can't open file %s\n", dot_file_name);
        return;
    }
    
    fprintf(svg_out_file, "digraph structs\n");
    fprintf(svg_out_file, "{\n");
    fprintf(svg_out_file, "\trankdir = UD;\n");
    fprintf(svg_out_file, "\t");
    if (node == NULL) {
        fprintf(svg_out_file, "\n}\n");
        fclose(svg_out_file);
        return;
    }
    int32_t depth = -1;
    
    GetSubTreeDepth(node, 0, &depth);
    for (int i = 0; i < depth + 1; i++) {
        fprintf(svg_out_file, "\ta%d[fillcolor = transparent, color = transparent, label = \"\"]\n", i);
    }
    fprintf(svg_out_file, "\t");
    for (int i = 0; i < depth; i++) {
        fprintf(svg_out_file, "a%d->", i);
    }
    fprintf(svg_out_file, "a%d[color = transparent];\n", depth);
    GraphicInfoDump(node, svg_out_file, 0, 0);

    fprintf(svg_out_file, "\n}\n");
    fclose(svg_out_file);

    char *arg = SystemCallArg(dot_file_name, "graph.svg");
    //printf("<%s>\n", arg);
    system(arg);
    free(arg);
}

void SetDOTFileName(char *file_name, time_t now) {

    struct tm *cur_t = localtime(&now);
    snprintf(file_name, FILE_MAX_LEN , "%d.%d.%d_%d.%d.%d.dot", cur_t->tm_hour, cur_t->tm_min, cur_t->tm_sec, cur_t->tm_mday, cur_t->tm_mon + 1, cur_t->tm_year + 1900);
    
}


char *SystemCallArg(const char *dot_file, const char *svg_file) {
    // TODO: snprintf DONE
    int32_t size_arg = strlen(dot_file) + strlen(svg_file) + FILE_MAX_LEN;

    char *arg = calloc(size_arg, sizeof(char));
    snprintf(arg, size_arg, "dot -Tsvg %s -o %s", dot_file, svg_file);

    return arg;
}

static void PrefixPrintFile(const TreeNode_t *node, FILE *out_file) {

    fprintf(out_file, "( ");
    if (node != NULL) {
        if (node->arg.arg_type == NUM_T) fprintf(out_file, "\"%lg\" ", node->arg.value);
        if (node->arg.arg_type == VAR_T) fprintf(out_file, "\"%c\" ", variables_data[(int)node->arg.value].var_sym);
        if (node->arg.arg_type == OP_T) fprintf(out_file, "\"%c\" ", operators_data[(int)node->arg.value].op_sym);
    }
    if (node->left != NULL) {
        PrefixPrintFile(node->left, out_file);
    }
    if (node->right != NULL) {
        PrefixPrintFile(node->right, out_file);
    }
    fprintf(out_file, ") ");
}

void PrefixOutFile(const TreeNode_t *node, const char *output_file) {
    if (node == NULL) {
        return;
    }
    FILE *out_file = fopen(output_file, "w");
    if (out_file == NULL) {
        fprintf(stderr, "Can't open file <%s> for prefix output\n", output_file);
        return;
    }
    PrefixPrintFile(node, out_file);
    fclose(out_file);
}

static TreeNode_t *ReadPrefixMakeTree(char **data, uint32_t *index) {
    char *buff_p = data[*index];
    while (buff_p[0] == ' ') buff_p++;
    if (strcmp(buff_p, ")") == 0) {
        return NULL;
    }
    if (strcmp(buff_p, "(") == 0) {
        (*index)++;
        uint32_t size_di = strlen(data[*index]);
        while (data[*index][size_di - 1] == ' ') {
            data[*index][size_di - 1] = '\0';
            size_di--;
            if (size_di == 0) {
                fprintf(stderr, "Empty node value\n");
            }
        }

        if (data[*index][size_di - 1] != '"' || data[*index][0] != '"') {
            fprintf(stderr, "Wrong node value format, must be in \"\", but got <%s>\n", data[*index]);
            return NULL;
        }

        data[*index][strlen(data[*index]) - 1] = '\0';
        TreeNode_t *node = CreateNode(DeterminateType(data[*index] + 1));
        (*index)++;
        buff_p = data[*index];
        while (buff_p[0] == ' ') buff_p++;

        if (strcmp(buff_p, ")") == 0) {
            return node;
        }
        
        TreeNode_t *l_node = ReadPrefixMakeTree(data, index);
        if (l_node == NULL) {
            fprintf(stderr, "Got (, but didn't get l_node\n");
            DestroyNode(node);
            return NULL;
        }
        LinkLeft(node, l_node);
        
        (*index)++;
        buff_p = data[*index];
        while (buff_p[0] == ' ') buff_p++;
        if (strcmp(buff_p, ")") == 0) {
            return node;
        }
        if (strcmp(buff_p, "(") == 0) {
            TreeNode_t *r_node = ReadPrefixMakeTree(data, index);
            if (r_node == NULL) {
                fprintf(stderr, "Got (, but didn't get r_node\n");
                DestroyNode(node);
                return NULL;
            }
            LinkRight(node, r_node);
            (*index)++;
            buff_p = data[*index];
            while (buff_p[0] == ' ') buff_p++;
            if (strcmp(buff_p, ")") == 0) {
                return node;
            }
            else {
                DestroyNode(node);
                fprintf(stderr, "Succesfully readed elem with left and right, but than got '(' (maybe three child node)\n");
                return NULL;
            }
        }
        DestroyNode(node);
    }
    fprintf(stderr, "File with tree is wrong, expected ( or ), got <%c>\n", data[*index][0]);
    return NULL;
}

 void ReadPrefixFromFile(Tree *tree, const char *output_file) {
    ReadReturn RR = ReadFromFile(output_file);
    // FIXME: check return DONE
    int words_amount = CountStringsAndSetEnds(RR.p, RR.size);
    if (words_amount == -1) {
        fprintf(stderr, "Can't count strings (file is wrong)\n");
        free(RR.p);
        return;
    }
    char** data = calloc(words_amount, sizeof(char*));
    if (data == NULL) {
        fprintf(stderr, "Can't calloc for prefix read\n");
        return;
    }
    SplitStrings(data, RR.p, RR.size);
    uint32_t index = 0;
    TreeNode_t *node = ReadPrefixMakeTree(data, &index);
    if (node == NULL) {
        free(data);
        free(RR.p);
        return;
    }
    free(data);
    free(RR.p);
    
    SetRoot(tree, node);
    //return tree;
    //return tree;
}



static void InfixPrintFile(const TreeNode_t *node, FILE *out_file) {

    fprintf(out_file, "( ");
    if (node->left != NULL) {
        InfixPrintFile(node->left, out_file);
    }
    if (node != NULL) {
        if (node->arg.arg_type == NUM_T) fprintf(out_file, "\"%lg\" ", node->arg.value);
        if (node->arg.arg_type == VAR_T) fprintf(out_file, "\"%c\" ", variables_data[(int)node->arg.value].var_sym);
        if (node->arg.arg_type == OP_T) fprintf(out_file, "\"%c\" ", operators_data[(int)node->arg.value].op_sym);
    }
    if (node->right != NULL) {
        InfixPrintFile(node->right, out_file);
    }
    fprintf(out_file, ") ");
}

void InfixOutFile(const TreeNode_t *node, const char *output_file) {
    FILE *out_file = fopen(output_file, "w");
    if (out_file == NULL) {
        fprintf(stderr, "Can't open file <%s> for prefix output\n", output_file);
        return;
    }
    InfixPrintFile(node, out_file);
    fclose(out_file);
}

static void PostfixPrintFile(const TreeNode_t *node, FILE *out_file) {

    fprintf(out_file, "( ");
    if (node->left != NULL) {
        PostfixPrintFile(node->left, out_file);
    }
    
    if (node->right != NULL) {
        PostfixPrintFile(node->right, out_file);
    }
    if (node != NULL) {
        if (node->arg.arg_type == NUM_T) fprintf(out_file, "\"%lg\" ", node->arg.value);
        if (node->arg.arg_type == VAR_T) fprintf(out_file, "\"%c\" ", variables_data[(int)node->arg.value].var_sym);
        if (node->arg.arg_type == OP_T) fprintf(out_file, "\"%c\" ", operators_data[(int)node->arg.value].op_sym);
    }
    fprintf(out_file, ") ");
}

void PostfixOutFile(const TreeNode_t *node, const char *output_file) {
    FILE *out_file = fopen(output_file, "w");
    if (out_file == NULL) {
        fprintf(stderr, "Can't open file <%s> for prefix output\n", output_file);
        return;
    }
    PostfixPrintFile(node, out_file);
    fclose(out_file);
}

node_arg DeterminateType(const char *value) {
    double val = 0;
    if (sscanf(value, "%lg", &val) == 1) {
        node_arg arg = {val, NUM_T};
        return arg;
    }
    if (strlen(value) != 1) {
        node_arg arg = {NAN, ERROR_T};
        return arg;
    }
    for (int i = 0; i < VARIABLES_AMOUNT; i++) {
        if (value[0] == variables_data[i].var_sym) {
            node_arg arg = {i, VAR_T};
            return arg;
        }
    }
    
    for (int i = 0; i < OPERATORS_AMOUNT; i++) {
        if (value[0] == operators_data[i].op_sym) {
            node_arg arg = {i, OP_T};
            return arg;
        }
    }
    node_arg arg = {NAN, ERROR_T};
    return arg;
}

static void InfixTexPrintFile(const TreeNode_t *node, FILE *out_file) {
    if (node->arg.arg_type == OP_T && operators_data[(int)node->arg.value].op_sym == '/') {
        fprintf(out_file, "\\frac{");
        if (node->left != NULL) {
            InfixTexPrintFile(node->left, out_file);
        }
        fprintf(out_file, "}{");
        if (node->right != NULL) {
            InfixTexPrintFile(node->right, out_file);
        }
        fprintf(out_file, "}");
    }
    else {
        fprintf(out_file, "( ");
        if (node->left != NULL) {
            InfixTexPrintFile(node->left, out_file);
        }
        if (node != NULL) {
            if (node->arg.arg_type == NUM_T) fprintf(out_file, "%lg ", node->arg.value);
            if (node->arg.arg_type == VAR_T) {
                fprintf(out_file, "%c ", variables_data[(int)node->arg.value].var_sym);
            }
            if (node->arg.arg_type == OP_T) {
                if (operators_data[(int)node->arg.value].op_sym != '*') {
                    fprintf(out_file, "%c ", operators_data[(int)node->arg.value].op_sym);
                }
                else if (operators_data[(int)node->arg.value].op_sym == '*'){
                    fprintf(out_file, "\\cdot ");
                }
            }
        }
        if (node->right != NULL) {
            InfixTexPrintFile(node->right, out_file);
        }
        fprintf(out_file, ") ");
    }
}

void CreateFLatexDump(TreeNode_t *node, const char *file_name) {
    FILE* tex_out_file = fopen(file_name, "w");
    if (tex_out_file == NULL) {
        fprintf(stderr, "Can't open file %s\n", file_name);
        return;
    }
    
    fprintf(tex_out_file, "\\documentclass[a4paper,20pt]{article}\n");
    fprintf(tex_out_file, "\\usepackage{extsizes}\n");
    fprintf(tex_out_file, "\\usepackage[utf8]{inputenc}\n");
    fprintf(tex_out_file, "\\usepackage[T2A]{fontenc}\n");
    fprintf(tex_out_file, "\\usepackage{amsmath,amssymb}\n");
    fprintf(tex_out_file, "\\usepackage{geometry}\n");
    fprintf(tex_out_file, "\\geometry{left=2cm, right=2cm, top=2cm, bottom=2cm}\n");
    fprintf(tex_out_file, "\\begin{document}\n");

    if (node == NULL) {
        fprintf(tex_out_file, "$$\n");
        fprintf(tex_out_file, "\\end{document}\n");
        fclose(tex_out_file);
        return;
    }
    fprintf(tex_out_file, "$");
    InfixTexPrintFile(node, tex_out_file);
    
    fprintf(tex_out_file, "$\n");
    fprintf(tex_out_file, "\\end{document}\n");
    fclose(tex_out_file);
}

double CalculateExpression(TreeNode_t *node, int32_t operator_type) {
    switch (operator_type) {
        case '+': {
            return CalculateNode(node->left) + CalculateNode(node->right);
        }
        case '-': {
            return CalculateNode(node->left) - CalculateNode(node->right);
        }
        case '*': {
            return CalculateNode(node->left) * CalculateNode(node->right);
        }
        case '/': {
            return CalculateNode(node->left) / CalculateNode(node->right);
        }
    }
    fprintf(stderr, "Can't find operator [%c], %d\n", operator_type, operator_type);
    return ERROR_OUTPUT;
}

double CalculateNode(TreeNode_t *node) {
    if (node->left == NULL && node->right == NULL) {
        if (node->arg.arg_type == NUM_T) {
            return node->arg.value;
        }
        else if (node->arg.arg_type == VAR_T) {
            return variables_data[(int)node->arg.value].value;
        }
        else if (node->arg.arg_type == OP_T) {
            fprintf(stderr, "Leaf operator\n");
            DumpNode(node);
            return ERROR_OUTPUT;
        }
        else {
            fprintf(stderr, "Wrong arg type\n");
            DumpNode(node);
            return ERROR_OUTPUT;
        }
    }
    else if (node->left != NULL && node->right != NULL && node->arg.arg_type == OP_T) {
        if (operators_data[(int32_t)node->arg.value].arg_amount == 2) {
            return CalculateExpression(node, operators_data[(int32_t)node->arg.value].op_sym);
        }
        else {
            fprintf(stderr, "Operator with %d have 2 args\n", operators_data[(int)node->arg.value].arg_amount);
            return ERROR_OUTPUT;
        }
    }
    else {
        fprintf(stderr, "There is no operators with less or more than 2 args\n");
        return ERROR_OUTPUT;
    }
}

double CalculateTree(Tree *tree) {
     return CalculateNode(tree->root);
}

/*
void DiffTree(Tree *tree) {
    printf("https://go-save.ru/49KMc");
}*/
