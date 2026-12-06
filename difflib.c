#include "oneginlib.h"
#include "difflib.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>
#include <math.h>
#include <time.h>


const operator_t operators_data[OPERATORS_AMOUNT] = {
    {IND_PLUS, '+', 2},
    {IND_MINUS, '-', 2},
    {IND_MULTIPLY, '*', 2},
    {IND_DIVIDE, '/', 2},
    {IND_POW, '^', 2}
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
    // if (arg.arg_type == NUM_T) printf("[%p], [%lg]\n", nodep, arg.value);
    // if (arg.arg_type == VAR_T) printf("[%p], [%c]\n", nodep, variables_data[(int)arg.value].var_sym);
    // if (arg.arg_type == OP_T) printf("[%p], [%c]\n", nodep, operators_data[(int)arg.value].op_sym);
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
    if (node->arg.arg_type == NUM_T) printf("Value: %lg\nType: NUM_T\n", node->arg.value);
    if (node->arg.arg_type == VAR_T) printf("Value: %c\nType: VAR_T\n", variables_data[(int)node->arg.value].var_sym);
    if (node->arg.arg_type == OP_T) printf("Value: %c\nType: OP_T\n", operators_data[(int)node->arg.value].op_sym);
    printf("Left: %p\n", node->left);
    printf("Right: %p\n", node->right);
    for (int i = 0; i < 30; i++) printf("-");
    printf("\n");
}

static void DestroyNode(TreeNode_t *node) {
    if (node == NULL) return;
    DestroyNode(node->left);
    DestroyNode(node->right);
    // if (node->arg.arg_type == NUM_T) printf("<%p>, <%lg>\n", node, node->arg.value);
    // if (node->arg.arg_type == VAR_T) printf("<%p>, <%c>\n", node, variables_data[(int)node->arg.value].var_sym);
    // if (node->arg.arg_type == OP_T) printf("<%p>, <%c>\n", node, operators_data[(int)node->arg.value].op_sym);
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



void GetSubTreeDepth(const TreeNode_t *node, int32_t depth, int32_t* max_depth) {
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
    snprintf(file_name, FILE_MAX_LEN , "Log/%d.%d.%d_%d.%d.%d.dot", cur_t->tm_hour, cur_t->tm_min, cur_t->tm_sec, cur_t->tm_mday, cur_t->tm_mon + 1, cur_t->tm_year + 1900);
    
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
            node_arg arg = {operators_data[i].op_num, OP_T};
            return arg;
        }
    }
    node_arg arg = {NAN, ERROR_T};
    return arg;
}

static int32_t DeleteBlancks(const TreeNode_t *node){
    return (node->left != NULL || node->right != NULL);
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
    else if (node->arg.arg_type == OP_T && operators_data[(int)node->arg.value].op_sym == '^') {
        if (node->left != NULL) {
            InfixTexPrintFile(node->left, out_file);
        }
        fprintf(out_file, "^{");
        if (node->right != NULL) {
            InfixTexPrintFile(node->right, out_file);
        }
        fprintf(out_file, "}");
    }
    else {
        if (DeleteBlancks(node)) fprintf(out_file, "( ");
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
        if (DeleteBlancks(node)) fprintf(out_file, ") ");
    }
}

void CreateFLatexDump(TreeNode_t *node, const char *file_name, int32_t mode, const char *open_mode) {
    if (mode != TEX_ALL && mode != TEX_BEGIN && mode != TEX_END && mode != TEX_EXP && mode != TEX_D_EXP) {
        if (mode == TEX_MES) {
            fprintf(stderr, "CreateFLatexDump isn't for mesages\n");
        }
        else {
            fprintf(stderr, "CreateFLatexDump: wrong mode got %d\n", mode);
        }
        return;
    }
    
    FILE* tex_out_file = fopen(file_name, open_mode);
    if (tex_out_file == NULL) {
        fprintf(stderr, "Can't open file %s\n", file_name);
        return;
    }
    if (mode == TEX_BEGIN || mode == TEX_ALL) {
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
    }
    if (mode == TEX_ALL || mode == TEX_EXP) {
        //fprintf(tex_out_file, "$");
        fprintf(tex_out_file, "\\begin{equation}\n");
        InfixTexPrintFile(node, tex_out_file);
        fprintf(tex_out_file, "\n\\end{equation}\n");
    }
    if (mode == TEX_D_EXP) {
        //fprintf(tex_out_file, "$");
        fprintf(tex_out_file, "\\begin{equation}\n\\left(");
        InfixTexPrintFile(node, tex_out_file);
        fprintf(tex_out_file, "\\right)'\n\\end{equation}\n");
    }
    if (mode == TEX_END || mode == TEX_ALL) {
        fprintf(tex_out_file, "\\end{document}\n");
    }
    fclose(tex_out_file);
}

void PrintMesFLatexDump(const char *file_name, const char *open_mode, const char *mes) {
    FILE* tex_out_file = fopen(file_name, open_mode);
    if (tex_out_file == NULL) {
        fprintf(stderr, "Can't open file %s\n", file_name);
        return;
    }
    fprintf(tex_out_file, "%s\n", mes);
    fclose(tex_out_file);
}

TreeNode_t *CalculateExpression(TreeNode_t *node, int32_t operator_type) {
    switch (operator_type) {
        case '+': {
            node_arg arg = {.value = node->left->arg.value + node->right->arg.value, .arg_type = NUM_T};
            DestroyNode(node);
            return CreateNode(arg);
        }
        case '-': {
            node_arg arg = {.value = node->left->arg.value - node->right->arg.value, .arg_type = NUM_T};
            DestroyNode(node);
            return CreateNode(arg);
        }
        case '*': {
            node_arg arg = {.value = node->left->arg.value * node->right->arg.value, .arg_type = NUM_T};
            DestroyNode(node);
            return CreateNode(arg);
        }
        case '/': {
            if (node->right->arg.value != 0) {
                node_arg arg = {.value = node->left->arg.value / node->right->arg.value, .arg_type = NUM_T};
                DestroyNode(node);
                return CreateNode(arg);
            }
            else {
                fprintf(stderr, "You are trying to /0\n");
                //DestroyNode(node);
                return NULL;
            }
        }
        case '^': {
            if ((node->right->arg.value != -1 && node->left->arg.value != 0) ||
             (node->right->arg.value < 0 && node->left->arg.value != (int)node->left->arg.value)) {
                node_arg arg = {.value = pow(node->left->arg.value, node->right->arg.value), .arg_type = NUM_T};
                DestroyNode(node);
                return CreateNode(arg);
            }
            else {
                fprintf(stderr, "You are trying to %lg^%lg\n", node->right->arg.value, node->left->arg.value);
                //DestroyNode(node);
                return NULL;
            }
        }
    }
    fprintf(stderr, "Can't find operator [%c], %d\n", operator_type, operator_type);
    //DestroyNode(node);
    return NULL;
}

TreeNode_t *CalculateNode(TreeNode_t *node) {
    if (node->left == NULL && node->right == NULL) {
        if (node->arg.arg_type == NUM_T) {
            return node;
        }
        else if (node->arg.arg_type == VAR_T) {
            node_arg arg = {.value = variables_data[(int)node->arg.value].value, .arg_type = NUM_T};
            TreeNode_t *new_node = CreateNode(arg);
            DestroyNode(node);
            return new_node;
        }
        else if (node->arg.arg_type == OP_T) {
            fprintf(stderr, "Leaf operator\n");
            DumpNode(node);
            return NULL;
        }
        else {
            fprintf(stderr, "Wrong arg type\n");
            DumpNode(node);
            return NULL;
        }
    }
    else if (node->left != NULL && node->right != NULL && node->arg.arg_type == OP_T) {
        if (operators_data[(int32_t)node->arg.value].arg_amount == 2) {
            
            TreeNode_t *l_node = CalculateNode(node->left);
            if (l_node == NULL) {
                fprintf(stderr, "Got NULL address\n");
                return NULL;
            }
            node->left = l_node;
            
            CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
            TreeNode_t *r_node = CalculateNode(node->right);
            
            if (r_node == NULL) {
                fprintf(stderr, "Got NULL address\n");
                return NULL;
            }
            node->right = r_node;
            CreateFLatexDump(node, "out.txt", TEX_EXP, "a");

            return CalculateExpression(node, operators_data[(int32_t)node->arg.value].op_sym);
        }
        else {
            fprintf(stderr, "Operator with %d have 2 args\n", operators_data[(int)node->arg.value].arg_amount);
            return NULL;
        }
    }
    else {
        fprintf(stderr, "There is no operators with less or more than 2 args\n");
        return NULL;
    }
}

double CalculateTree(Tree *tree) {
    if (tree == NULL || tree->root == NULL) {
        fprintf(stderr, "CalculateTree: you gave NULL tree\n");
        return NAN;
    }
    CreateFLatexDump(tree->root, "out.txt", TEX_BEGIN, "w");
    CreateFLatexDump(tree->root, "out.txt", TEX_EXP, "a");
    TreeNode_t *get_t = CalculateNode(tree->root);
    CreateFLatexDump(get_t, "out.txt", TEX_EXP, "a");
    CreateFLatexDump(get_t, "out.txt", TEX_END, "a");
    if (get_t == NULL) {
        fprintf(stderr, "Can't calculate tree\n");
        return NAN;
    }
    tree->root = get_t;
    return tree->root->arg.value;
}

static TreeNode_t *CopyNodes(TreeNode_t *node) {
    if (node != NULL) {
        TreeNode_t *new_node = CreateNode(node->arg);
        new_node->left = CopyNodes(node->left);
        new_node->right = CopyNodes(node->right);
        return new_node;
    }
    else {
        return NULL;
    }
}

Tree CopyTree(Tree *tree) {
    if (tree == NULL || tree->root == NULL) {
        fprintf(stderr, "CopyTree: you gave NULL tree\n");
        Tree new_tree = {};
        return new_tree;
    }
    Tree new_tree = {.root = CopyNodes(tree->root)};
    return new_tree;
}

TreeNode_t *DiffNode(TreeNode_t *node) {
    switch(node->arg.arg_type) {
        case NUM_T: {
            PrintMesFLatexDump("out.txt", "a", GetNormMessage());
            CreateFLatexDump(node, "out.txt", TEX_D_EXP, "a");
            node->arg.value = 0;
            PrintMesFLatexDump("out.txt", "a", GetFunMessage());
            CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
            return node;
        }
        case VAR_T: {
            PrintMesFLatexDump("out.txt", "a", GetNormMessage());
            CreateFLatexDump(node, "out.txt", TEX_D_EXP, "a");
            node->arg.value = 1;
            node->arg.arg_type = NUM_T;
            PrintMesFLatexDump("out.txt", "a", GetFunMessage());
            CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
            return node;
        }
        case OP_T: {
            switch(operators_data[(int)node->arg.value].op_sym) {
                case '+': {
                    TreeNode_t *l_node = DiffNode(node->left);

                    if (l_node == NULL) {
                        fprintf(stderr, "DiffNode: got NULL node from left of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    PrintMesFLatexDump("out.txt", "a", GetFunMessage());

                    TreeNode_t *r_node = DiffNode(node->right);
                    if (r_node == NULL) {
                        fprintf(stderr, "DiffNode: got NULL node from right of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    PrintMesFLatexDump("out.txt", "a", "Получилось\n");
                    CreateFLatexDump(node, "out.txt", TEX_EXP, "a");

                    node->left = l_node;
                    node->right = r_node;
                    TreeGDToNewFile(node);
                    return node;
                }
                case '-': {
                    TreeNode_t *l_node = DiffNode(node->left);

                    if (l_node == NULL) {
                        fprintf(stderr, "DiffNode: got NULL node from left of\n");
                        DumpNode(node);
                        return NULL;
                    }

                    TreeNode_t *r_node = DiffNode(node->right);
                    if (r_node == NULL) {
                        fprintf(stderr, "DiffNode: got NULL node from right of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    PrintMesFLatexDump("out.txt", "a", "Получилось\n");
                    CreateFLatexDump(node, "out.txt", TEX_EXP, "a");

                    node->left = l_node;
                    node->right = r_node;
                    TreeGDToNewFile(node);
                    return node;
                }
                case '*': {
                    CreateFLatexDump(node, "out.txt", TEX_D_EXP, "a");
                    TreeNode_t *copy_l_node = CopyNodes(node->left);
                    TreeNode_t *copy_r_node = CopyNodes(node->right);
                    TreeNode_t *l_node = DiffNode(node->left);
                    
                    if (l_node == NULL) {
                        DestroyNode(copy_l_node);
                        DestroyNode(copy_r_node);
                        fprintf(stderr, "DiffNode: got NULL node from left of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    
                    TreeNode_t *r_node = DiffNode(node->right);
                    if (r_node == NULL) {
                        DestroyNode(copy_l_node);
                        DestroyNode(copy_r_node);
                        fprintf(stderr, "DiffNode: got NULL node from right of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    node_arg arg = {.value = operators_data[IND_MULTIPLY].op_num, OP_T};
                    
                    node->arg.value = operators_data[IND_PLUS].op_num;
                    
                    TreeNode_t *new_l_node = CreateNode(arg);
                    TreeNode_t *new_r_node = CreateNode(arg);
                    
                    new_l_node->left = UnlinckLeft(node);
                    new_l_node->right = copy_r_node;

                    new_r_node->left = copy_l_node;
                    new_r_node->right = UnlinckRight(node);

                    node->left = new_l_node;
                    node->right = new_r_node;

                    return node;
                }
                case '/': {
                    CreateFLatexDump(node, "out.txt", TEX_D_EXP, "a");
                    TreeNode_t *copy_l_node = CopyNodes(node->left);
                    TreeNode_t *copy_r_node = CopyNodes(node->right);
                    TreeNode_t *l_node = DiffNode(node->left);
                    
                    if (l_node == NULL) {
                        DestroyNode(copy_l_node);
                        DestroyNode(copy_r_node);
                        fprintf(stderr, "DiffNode: got NULL node from left of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    
                    TreeNode_t *r_node = DiffNode(node->right);
                    if (r_node == NULL) {
                        DestroyNode(copy_l_node);
                        DestroyNode(copy_r_node);
                        fprintf(stderr, "DiffNode: got NULL node from right of\n");
                        DumpNode(node);
                        return NULL;
                    }
                    node_arg arg = {.value = operators_data[IND_MINUS].op_num, OP_T};
                    TreeNode_t *l_minus_node = CreateNode(arg);

                    arg.value = operators_data[IND_MULTIPLY].op_num;
                    TreeNode_t *l_l_mult_node = CreateNode(arg);
                    TreeNode_t *l_r_mult_node = CreateNode(arg);
                    l_l_mult_node->left = l_node;
                    l_l_mult_node->right = copy_r_node;
                    l_r_mult_node->left = r_node;
                    l_r_mult_node->right = copy_l_node;

                    l_minus_node->left = l_l_mult_node;
                    l_minus_node->right = l_r_mult_node;

                    node->left = l_minus_node;

                    arg.value = operators_data[IND_POW].op_num;
                    TreeNode_t *r_pow_node = CreateNode(arg);

                    TreeNode_t *sec_copy_r_node = CopyNodes(copy_r_node);
                    r_pow_node->left = sec_copy_r_node;

                    arg.value = 2;
                    arg.arg_type = NUM_T;
                    r_pow_node->right = CreateNode(arg);

                    node->right = r_pow_node;

                    return node;
                }
                default: {
                    fprintf(stderr, "DiffNode: Can't find op %c\n", operators_data[(int)node->arg.value].op_sym);
                    return NULL;
                }
            }
        }
        default: {
            fprintf(stderr, "DiffNode: wrong node arg type %d\n", node->arg.arg_type);
            return NULL;
        }
    }
}

void DiffTree(Tree *tree) {
    if (tree == NULL || tree->root == NULL) {
        fprintf(stderr, "DiffTree: got NULL tree\n");
        return;
    }
    SetsrandSeed();
    CreateFLatexDump(tree->root, "out.txt", TEX_BEGIN, "w");
    PrintMesFLatexDump("out.txt", "a", "Задание: взять производную от:\n");
    CreateFLatexDump(tree->root, "out.txt", TEX_EXP, "a");
    TreeNode_t *get_t = DiffNode(tree->root);
    if (get_t == NULL) {
        //DestroyNode(get_t);
        CreateFLatexDump(get_t, "out.txt", TEX_END, "a");
        fprintf(stderr, "DiffTree: tree for differentiation is wrong\n");
        return;
    }
    CreateFLatexDump(get_t, "out.txt", TEX_EXP, "a");
    CreateFLatexDump(get_t, "out.txt", TEX_END, "a");
    
    //DumpNode(get_t->right);
    //DumpNode(diff_node);
    //DumpNode(diff_tree.root);
    //SetRoot(&diff_tree, diff_node);
}

void EasyDiffTree() {
    printf("https://go-save.ru/49KMc");
}

void SetsrandSeed() {
    srand((unsigned int)time(NULL));
}

char *GetFunMessage(){    
    uint32_t mes_id = rand() % MESSAGES_AMOUNT;
    switch (mes_id) {
        case 0: {
            return "Очевидно\n";
        }
        case 1: {
            return "Путём нехитрых преобразований получим\n";
        }
        case 2: {
            return "Опуская математические подробности\n";
        }
        case 3: {
            return "Никто в 3 часа ночи не будет проверять\n";
        }
        case 4: {
            return "Используя метод, доказанный на лекции\n";
        }
        case 5: {
            return "Вам на лекции докажут\n";
        }
        case 6: {
            return "Оставим в качестве упражнения\n";
        }
        default: {
            return "Неверная генерация сообщения\n";
        }
    }
}

char *GetNormMessage(){    
    uint32_t mes_id = rand() % 1;
    switch (mes_id) {
        case 0: {
            return "Вычислим:\n";
        }
        default: {
            return "Неверная генерация сообщения\n";
        }
    }
}
