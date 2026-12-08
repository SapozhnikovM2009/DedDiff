#ifndef DIFFLIB_H
#define DIFFLIB_H

#include <stdint.h>
#include <stdio.h>
#include <time.h>




#define FILE_NAME_LENGTH 50
#define MAX_VAL_SIZE 1000
#define MAX_SP_SIZE "999"

#define FILE_MAX_LEN 100

#define MAX_ANS_LEN 6

#define ONE (TreeNode_t*)1

#define OPERATORS_AMOUNT 5
#define VARIABLES_AMOUNT 1

#define X_ORD 0

#define MESSAGES_AMOUNT 6

enum {
    NOT_FOUND = -1,
    FOUND = 1
};

enum {
    ERROR_OUTPUT = -1,
    NORMAL_OUTPUT = 0
};

enum {
    ERROR_T = -1,
    VAR_T = 0,
    OP_T = 1,
    NUM_T = 2
};

enum {
    TEX_BEGIN = 0,
    TEX_END = 1,
    TEX_EXP = 2,
    TEX_ALL = 3,
    TEX_MES = 4,
    TEX_D_EXP = 5
};

enum {
    IND_PLUS = 0,
    IND_MINUS = 1,
    IND_MULTIPLY = 2,
    IND_DIVIDE = 3,
    IND_POW = 4
};

enum {
    NOT_NEED = 0,
    NEED = 1
};

enum {
    NOT_SIMPLIFIED = 0,
    SIMPLIFIED = 1
};

#define _DL DiffNode(node->left)
#define _DR DiffNode(node->right)
#define _CL CopyNodes(node->left)
#define _CR CopyNodes(node->right)
#define _ADD(l_node, r_node) CreateNodeLR(IND_PLUS, OP_T, l_node, r_node)
#define _MUL(l_node, r_node) CreateNodeLR(IND_MULTIPLY, OP_T, l_node, r_node)
#define _MINUS(l_node, r_node) CreateNodeLR(IND_MINUS, OP_T, l_node, r_node)
#define _DIV(l_node, r_node) CreateNodeLR(IND_DIVIDE, OP_T, l_node, r_node)
#define _POW(l_node, r_node) CreateNodeLR(IND_POW, OP_T, l_node, r_node)

typedef struct{
    double value;
    int32_t arg_type;
}node_arg;

typedef struct TreeNode_t TreeNode_t;

struct TreeNode_t{
    node_arg arg;
    struct TreeNode_t *left;
    struct TreeNode_t *right;
};

typedef struct{
    TreeNode_t *root;
}Tree;

typedef struct{
    int32_t op_num;
    char op_sym;
    int32_t arg_amount;
}operator_t;

typedef struct{
    int value;
    char var_sym;
}variable_t;

TreeNode_t *CreateNode(double value, int32_t arg_type); //+
TreeNode_t *CreateNodeLR(double value, int32_t arg_type, TreeNode_t *left, TreeNode_t *right);
void SetRoot(Tree *tree, TreeNode_t *node); //-
void DumpNode(TreeNode_t *node); //-
void DestroyTree(Tree *tree); //+
void LinkLeft(TreeNode_t *node, TreeNode_t *l_node); //+
void LinkRight(TreeNode_t *node, TreeNode_t *r_node); //+
void NodeGraphicDump(TreeNode_t *node, const char *file_name); //-
void GetSubTreeDepth(const TreeNode_t *node, int32_t depth, int32_t* max_depth); //-
void TreeGDToNewFile(TreeNode_t *node); //-
void SetDOTFileName(char *file_name, time_t now);
char *SystemCallArg(const char *dot_file, const char *svg_file);
void PrefixOutFile(const TreeNode_t *node, const char *output_file);
void InfixOutFile(const TreeNode_t *node, const char *output_file);
void PostfixOutFile(const TreeNode_t *node, const char *output_file);
void ReadPrefixFromFile(Tree *tree, const char *output_file);
TreeNode_t *UnlinckLeft(TreeNode_t *node);
TreeNode_t *UnlinckRight(TreeNode_t *node);
int CountStringsAndSetEnds(char* str, int size);
node_arg DeterminateType(const char *value);
void CreateFLatexDump(TreeNode_t *node, const char *file_name, int32_t mode, const char *open_mode);
TreeNode_t *CalculateNode(TreeNode_t *node); // !!! НЕ ЗАБУДЬ ПРИСВАИВАТЬ, ЭТА ФУНКЦИЯ СОЗДАЁТ НОВЫЙ УЗЕЛ !!!
TreeNode_t *CalculateExpression(TreeNode_t *node, int32_t operator_type);
double CalculateTree(Tree *tree);
Tree CopyTree(Tree *tree);
TreeNode_t *DiffTree(Tree *tree);
void EasyDiffTree();
void PrintMesFLatexDump(const char *file_name, const char *open_mode, const char *mes);
void SetsrandSeed();
char *GetFunMessage();
char *GetNormMessage();
int32_t SimplifyConst(TreeNode_t *node);
int32_t VerifyNode(TreeNode_t *node);
int32_t SimplifyNeutElem(TreeNode_t *node, TreeNode_t *parent, Tree *tree);
void SimplifyExp(Tree *tree);

#endif