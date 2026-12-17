#ifndef DIFFLIB_H
#define DIFFLIB_H

#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define FILE_NAME_LEN 100

#define COUNT_OF(ARRAY) (sizeof(ARRAY) / sizeof(ARRAY[0]))
#define VARIABLES_AMOUNT 3

//////////////////////////
//////////////////////////
//////////////////////////
// FIXME: use typed enums DONE
typedef enum {
    NOT_FOUND = -1,
    FOUND = 1
}var_found;

typedef enum {
    ERROR_OUTPUT = -1,
    NORMAL_OUTPUT = 0
}output_okey;

typedef enum {
    ERROR_T = -1,
    VAR_T = 0,
    OP_T = 1,
    NUM_T = 2
}node_arg_t;

typedef enum {
    TEX_BEGIN = 0,
    TEX_END = 1,
    TEX_EXP = 2,
    TEX_ALL = 3,
    TEX_MES = 4,
    TEX_D_EXP = 5
}tex_format;

typedef enum {
    IND_PLUS = 0,
    IND_MINUS = 1,
    IND_MULTIPLY = 2,
    IND_DIVIDE = 3,
    IND_POW = 4,
    IND_SIN = 5,
    IND_COS = 6,
    IND_LN = 7,
    IND_KALINICH = 8
}op_ind;

typedef enum {
    NOT_NEED = 0,
    NEED = 1
}need_brackets;


// TODO: union
typedef struct{
    double value;
    node_arg_t arg_type;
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
    op_ind op_num;
    char op_sym;
    int32_t arg_amount;
    char *full_op;
    int32_t (*SimplFunc)(TreeNode_t **node, TreeNode_t **parent, Tree **tree);
    TreeNode_t *(*DiffFunc)(const TreeNode_t *node, int32_t ind_diff_var);
}operator_t;

typedef struct{
    double value;
    char *var_name;
}variable_t;

typedef struct{
    variable_t *var_data;
    size_t size;
    size_t capacity;
}table_of_variables;

TreeNode_t *CreateNode(double value, node_arg_t arg_type); //+
TreeNode_t *CreateNodeLR(double value, node_arg_t arg_type, TreeNode_t *left, TreeNode_t *right);
void DumpNode(TreeNode_t *node); //-
void DestroyTree(Tree *tree); //+
void GetSubTreeDepth(const TreeNode_t *node, int32_t depth, int32_t* max_depth); //-
void SaveGraphicDump(TreeNode_t *node); //-
void SetDOTFileName(char *file_name, time_t now);
char *SystemCallArg(const char *dot_file, const char *svg_file);
void PrefixOutFile(const TreeNode_t *node, const char *output_file);
void InfixOutFile(const TreeNode_t *node, const char *output_file);
void PostfixOutFile(const TreeNode_t *node, const char *output_file);
void ReadPrefixFromFile(Tree *tree, const char *output_file);
int CountStringsAndSetEnds(char* str, int size);
node_arg DeterminateType(const char *value);
void CreateFLatexDump(const TreeNode_t *node, FILE *tex_out_file, tex_format mode);
TreeNode_t *CalculateNode(TreeNode_t *node); // !!! НЕ ЗАБУДЬ ПРИСВАИВАТЬ, ЭТА ФУНКЦИЯ СОЗДАЁТ НОВЫЙ УЗЕЛ !!!
TreeNode_t *CalculateExpression(TreeNode_t *node, int32_t operator_type);
double CalculateTree(Tree *tree);
TreeNode_t *DiffTree(const Tree *tree, FILE *tex_dump_file, int32_t ind_diff_var);
TreeNode_t *DiffNode(const TreeNode_t *node, int32_t ind_diff_var);
TreeNode_t *CopyNodes(TreeNode_t *node);
void EasyDiffTree();
const char *GetFunMessage();
var_found FindVar(const TreeNode_t *node, int32_t ind_diff_var);
void DestroyNode(TreeNode_t *node);
int32_t GetDiffVarInd(const char *var_name);

int32_t VarTableInit(table_of_variables* tov, size_t capacity);
void VarTableAdd(table_of_variables* tov, variable_t elem);
int32_t VarTableFind(const table_of_variables* tov, variable_t elem);
void FullTable(TreeNode_t *node, table_of_variables *tov);

#endif
