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


TreeNode_t *CreateNode(double value, int32_t arg_type) {
    TreeNode_t *nodep = calloc(1, sizeof(TreeNode_t));
    if (nodep == NULL) {
        fprintf(stderr, "Can't create node\n");
        return NULL;
    }
    nodep->left = NULL;
    nodep->right = NULL;
    nodep->arg.value = value;
    nodep->arg.arg_type = arg_type;
    return nodep;
}

TreeNode_t *CreateNodeLR(double value, int32_t arg_type, TreeNode_t *left, TreeNode_t *right) {
    TreeNode_t *nodep = calloc(1, sizeof(TreeNode_t));
    if (nodep == NULL) {
        fprintf(stderr, "Can't create node\n");
        return NULL;
    }
    nodep->left = left;
    nodep->right = right;
    nodep->arg.value = value;
    nodep->arg.arg_type = arg_type;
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
    node = NULL;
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

        node_arg arg = DeterminateType(data[*index] + 1);
        TreeNode_t *node = CreateNode(arg.value, arg.arg_type);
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

// static int32_t DeleteBrackets(const TreeNode_t *node){
//     return (node->left != NULL || node->right != NULL);
// }

static void InfixTexPrintFile(const TreeNode_t *node, FILE *out_file, int16_t bracket_need) {
    if (node->arg.arg_type == OP_T && operators_data[(int)node->arg.value].op_sym == '/') {
        fprintf(out_file, "\\frac{");
        if (node->left != NULL) {
            InfixTexPrintFile(node->left, out_file, NOT_NEED);
        }
        fprintf(out_file, "}{");
        if (node->right != NULL) {
            InfixTexPrintFile(node->right, out_file, NOT_NEED);
        }
        fprintf(out_file, "}");
    }
    else if (node->arg.arg_type == OP_T && operators_data[(int)node->arg.value].op_sym == '^') {
        if (node->left != NULL) {
            InfixTexPrintFile(node->left, out_file, NEED);
        }
        fprintf(out_file, "^{");
        if (node->right != NULL) {
            InfixTexPrintFile(node->right, out_file, NOT_NEED);
        }
        fprintf(out_file, "}");
    }
    else {
        if ((node->left != NULL || node->right != NULL) && bracket_need == NEED) fprintf(out_file, "( ");
        if (node->left != NULL) {
            if (node->arg.arg_type == OP_T && node->arg.value == IND_PLUS) InfixTexPrintFile(node->left, out_file, NOT_NEED);
            else InfixTexPrintFile(node->left, out_file, NEED);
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
            if (node->arg.arg_type == OP_T && node->arg.value == IND_PLUS) InfixTexPrintFile(node->right, out_file, NOT_NEED);
            else InfixTexPrintFile(node->right, out_file, NEED);
        }
        if ((node->left != NULL || node->right != NULL) && bracket_need == NEED) fprintf(out_file, ") ");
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
        InfixTexPrintFile(node, tex_out_file, NOT_NEED);
        fprintf(tex_out_file, "\n\\end{equation}\n");
    }
    if (mode == TEX_D_EXP) {
        //fprintf(tex_out_file, "$");
        fprintf(tex_out_file, "\\begin{equation}\n\\left(");
        InfixTexPrintFile(node, tex_out_file, NEED);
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
            double val1 = node->left->arg.value;
            double val2 = node->right->arg.value;
            DestroyNode(node);
            return CreateNode(val1 + val2, NUM_T);
        }
        case '-': {
            double val1 = node->left->arg.value;
            double val2 = node->right->arg.value;
            DestroyNode(node);
            return CreateNode(val1 - val2, NUM_T);
        }
        case '*': {
            double val1 = node->left->arg.value;
            double val2 = node->right->arg.value;
            DestroyNode(node);
            return CreateNode(val1 * val2, NUM_T);
        }
        case '/': {
            if (node->right->arg.value != 0) {
                double val1 = node->left->arg.value;
                double val2 = node->right->arg.value;
                DestroyNode(node);
                return CreateNode(val1 / val2, NUM_T);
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
                double val1 = node->left->arg.value;
                double val2 = node->right->arg.value;
                DestroyNode(node);
                return CreateNode(pow(val1, val2), NUM_T);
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

TreeNode_t *CalculateNode(TreeNode_t *node) { // !!! НЕ ЗАБУДЬ ПРИСВАИВАТЬ, ЭТА ФУНКЦИЯ СОЗДАЁТ НОВЫЙ УЗЕЛ !!!
    if (node->left == NULL && node->right == NULL) {
        if (node->arg.arg_type == NUM_T) {
            return node;
        }
        else if (node->arg.arg_type == VAR_T) {
            TreeNode_t *new_node = CreateNode(variables_data[(int)node->arg.value].value, NUM_T);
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
            
            TreeNode_t *r_node = CalculateNode(node->right);
            
            if (r_node == NULL) {
                fprintf(stderr, "Got NULL address\n");
                return NULL;
            }
            node->right = r_node;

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
        TreeNode_t *new_node = CreateNode(node->arg.value, node->arg.arg_type);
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

static int32_t FindVar(TreeNode_t *node) {
    if (node->arg.arg_type == VAR_T) {
        return FOUND;
    }
    if (node->left == NULL && node->right == NULL) {
        return NOT_FOUND;
    }
    else if (node->left != NULL && node->right != NULL) {
        if (FindVar(node->left) == FOUND || FindVar(node->right) == FOUND) {
            return FOUND;
        }
        else {
            return NOT_FOUND;
        }
    }
    else if (node->left != NULL) {
        if (FindVar(node->left) == FOUND) {
            return FOUND;
        }
        else {
            return NOT_FOUND;
        }
    }
    else{
        if (FindVar(node->right) == FOUND) {
            return FOUND;
        }
        else {
            return NOT_FOUND;
        }
    }
}

TreeNode_t *DiffNode(TreeNode_t *node) {
    if (node == NULL) {
        fprintf(stderr, "Node with operator doesn't have daughter nodes\n");
        return NULL;
    }

    switch(node->arg.arg_type) {
        case NUM_T: {
            return CreateNode(0, NUM_T);
        }
        case VAR_T: {
            return CreateNode(1, NUM_T);
        }
        case OP_T: {
            switch(operators_data[(int)node->arg.value].op_sym) {
                case '+': {
                    return _ADD(_DL, _DR);
                }
                case '-': {
                    return _MINUS(_DL, _DR);
                }
                case '*': {
                    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                }
                case '/': {
                    return _DIV(_MINUS(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, CreateNode(2, NUM_T)));
                }
                case '^': {
                    int32_t find_var_l = FindVar(node->left);
                    int32_t find_var_r = FindVar(node->right);
                    if (find_var_l == NOT_FOUND && find_var_r == NOT_FOUND) {
                        return CreateNode(0, NUM_T);
                    }
                    else if (find_var_l == FOUND && find_var_r == NOT_FOUND) {
                        return _MUL(_MUL(_CR, _POW(_CL, _MINUS(_CR, CreateNode(1, NUM_T)))), _DL);
                    }
                    else {
                        return NULL;
                    }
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

TreeNode_t *DiffTree(Tree *tree) {
    if (tree == NULL || tree->root == NULL) {
        fprintf(stderr, "DiffTree: got NULL tree\n");
        return NULL;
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
        return NULL;
    }
    PrintMesFLatexDump("out.txt", "a", "Получим:\n");
    CreateFLatexDump(get_t, "out.txt", TEX_EXP, "a");
    PrintMesFLatexDump("out.txt", "a", "Упростим:\n");
    Tree new_tree = {.root = get_t};
    SimplifyExp(&new_tree);
    CreateFLatexDump(new_tree.root, "out.txt", TEX_EXP, "a");
    CreateFLatexDump(new_tree.root, "out.txt", TEX_END, "a");
    //SimplifyConst(get_t);
    //PrintMesFLatexDump("out.txt", "a", "Упростим\n");
    //CreateFLatexDump(get_t, "out.txt", TEX_EXP, "a");
    //CreateFLatexDump(get_t, "out.txt", TEX_END, "a");
    return new_tree.root;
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

int32_t SimplifyConst(TreeNode_t *node){
   
    if (node->left == NULL && node->right == NULL) return 0;
    int32_t ret_val = 0;
    if (FindVar(node->left) == NOT_FOUND) {
        if (node->left->arg.arg_type != NUM_T) {
            node->left = CalculateNode(node->left);
            ret_val++;
        }
    }
    else {
        ret_val += SimplifyConst(node->left);
    }
    if (FindVar(node->right) == NOT_FOUND) {
        if (node->right->arg.arg_type != NUM_T) {
            node->right = CalculateNode(node->right);
            ret_val++;
        }
    }
    else {
        ret_val += SimplifyConst(node->right);
    }
    return ret_val;
}

static int32_t SimplMULDIVPOW(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    if (((*node)->left->arg.arg_type == NUM_T && ((*node)->left->arg.value == 0 || ((*node)->left->arg.value == 1 && (*node)->arg.value == IND_POW))) ||
     ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0 && (*node)->arg.value == IND_MULTIPLY)) {
        double save_val = (*node)->left->arg.value;
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = save_val;
        return SIMPLIFIED;
    }
    else if ((*node)->right->arg.arg_type == NUM_T && (*node)->right->arg.value == 0 && (*node)->arg.value == IND_POW) {
        DestroyNode((*node)->right);
        DestroyNode((*node)->left);
        (*node)->left = NULL;
        (*node)->right = NULL;
        (*node)->arg.arg_type = NUM_T;
        (*node)->arg.value = 1;
        return SIMPLIFIED;
    }
    else if ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 1 && (*node)->arg.value == IND_MULTIPLY) {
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

static int32_t SimplPLUSMINUS(TreeNode_t **node, TreeNode_t **parent, Tree **tree) {
    if ((*node)->left->arg.arg_type == NUM_T && (*node)->left->arg.value == 0 && (*node)->arg.value == IND_PLUS) {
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

int32_t SimplifyNeutElem(TreeNode_t *node, TreeNode_t *parent, Tree *tree) {
    int32_t ret_val = 0;
    if (node->arg.arg_type == OP_T) {
        if (node->arg.value == IND_MULTIPLY || node->arg.value == IND_DIVIDE || node->arg.value == IND_POW) {
            // CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
            // PrintMesFLatexDump("out.txt", "a", "Упростили */^, получилось:\n");
            ret_val += SimplMULDIVPOW(&node, &parent, &tree);
            // CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
        }
        else if (node->arg.value == IND_PLUS || node->arg.value == IND_MINUS) {
            // CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
            // PrintMesFLatexDump("out.txt", "a", "Упростили +-, получилось:\n");
            ret_val += SimplPLUSMINUS(&node, &parent, &tree);
            // CreateFLatexDump(node, "out.txt", TEX_EXP, "a");
        }
    }
    //DumpNode(parent);
    //DumpNode(node);
    if (node != NULL && node->left != NULL) {
        // DumpNode(node);
        // printf("Вызван левый\n");
        ret_val += SimplifyNeutElem(node->left, node, tree);
    }
    if (node != NULL && node->right != NULL) {
        // DumpNode(node);
        // printf("Вызван правый\n");
        // DumpNode(node->right);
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

void SimplifyExp(Tree *tree) {
    int32_t difference_neut = 1;
    int32_t difference_const = 1;
    while (difference_neut != 0 || difference_const != 0) {
        difference_const = SimplifyConst(tree->root);
        difference_neut = SimplifyNeutElem(tree->root, NULL, tree);
    }
}
