#include "difflib.h"
#include "calculatorlib.h"
#include "oneginlib.h"
#include "Simplify.h"
#include <assert.h>
#include <stdlib.h>

// TODO: cmdline
// 1. Mode select
// 2. Input file select (probably stdin by default)
// 3. Output file (probably stdout by default)
// 4. man getopt
// 5. Set variable values
// example: ./differentiator --diff -i in.expr -e explanations.pdf --var x=34 --var y=32 --diffvar x

// TODO:
// рекурсивный спуск

// TODO:
// sin, cos, sh, ch, th, arctg, exp...
// /0 исправь, проверка аргумента логарифма...

// поправить fprintf(stderr) ->assert, если проверяется инвариант
// NOTE: CONST ГДЕ ТЫ НЕ МЕНЯЕШЬ ПЕРЕМЕННЫЕ

// NOTE: в целом задумываться о проектировании интерфейсов до их написания

// TODO: /0 ИСПРАВИТЬ, ln(-1)

int main(int argc, char **argv) {
    if (argc != 3 && argc != 4) {
        fprintf(stderr, "Usage: ./test in.txt out.txt [var]\n");
        return 1;
    }
    int32_t ind_diff_var = 0;
    if (argc == 4) {
        ind_diff_var = GetDiffVarInd(argv[3]);
        if (ind_diff_var == ERROR_OUTPUT) {
            fprintf(stderr, "Can't find variable: <%s>\n", argv[3]);
            return ERROR_OUTPUT;
        }
    }

    Tree tree = {};
    ReadReturn RR = ReadFromFile(argv[1]);
    tree.root = GetG(RR.p);
    free(RR.p);

    if (tree.root == NULL) {
        return ERROR_OUTPUT;
    }
    
    TreeGDToNewFile(tree.root);

    FILE *tex_dump_file = fopen(argv[2], "w");
    
    CreateFLatexDump(tree.root, tex_dump_file, TEX_BEGIN);
    fprintf(tex_dump_file, "Задание: найти:\n");
    CreateFLatexDump(tree.root, tex_dump_file, TEX_D_EXP);

    Tree diff_tree = {.root = DiffTree(&tree, tex_dump_file, ind_diff_var)};
    if (diff_tree.root == NULL) {
        DestroyTree(&tree);
        return ERROR_OUTPUT;
    }

    fprintf(tex_dump_file, "Получим:\n");
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_EXP);

    fprintf(tex_dump_file, "Упростим:\n");
    if (SimplifyExp(&diff_tree) == ERROR_OUTPUT) {
        DestroyTree(&tree);
        DestroyTree(&diff_tree);
        return -1;
    }
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_EXP);
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_END);

    DestroyTree(&tree);
    DestroyTree(&diff_tree);

    return 0;
}
