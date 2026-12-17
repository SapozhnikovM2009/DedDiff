#include "difflib.h"
#include "calculatorlib.h"
#include "oneginlib.h"
#include "Simplify.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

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
    if (argc != 4 && argc != 5) {
        fprintf(stderr, "Usage: ./test in.txt out.txt exp_format [var]\n");
        return ERROR_OUTPUT;
    }

    Tree tree = {};
    if (strcmp(argv[3], "infix") == 0) {
        ReadReturn RR = ReadFromFile(argv[1]);
        if (RR.p == NULL) {
            fprintf(stderr, "Can't read from file <%s>\n", argv[1]);
            return ERROR_OUTPUT;
        }
        tree.root = GetG(RR.p);
        free(RR.p);
    }
    else if (strcmp(argv[3], "prefix") == 0) {
        ReadPrefixFromFile(&tree, argv[1]);
    }
    
    int32_t ind_diff_var = 0;
    if (argc == 5) {
        ind_diff_var = GetDiffVarInd(argv[4]);
        if (ind_diff_var == ERROR_OUTPUT) {
            fprintf(stderr, "Can't find variable: <%s>\n", argv[3]);
            return ERROR_OUTPUT;
        }
    }
    

    if (tree.root == NULL) {
        return ERROR_OUTPUT;
    }
    
    

    FILE *tex_dump_file = fopen(argv[2], "w");
    if (tex_dump_file == NULL) {
        DestroyTree(&tree);
        perror("fopen");
        return ERROR_OUTPUT;
    }
    
    CreateFLatexDump(tree.root, tex_dump_file, TEX_BEGIN);
    fprintf(tex_dump_file, "Задание: найти:\n");
    CreateFLatexDump(tree.root, tex_dump_file, TEX_D_EXP);

    Tree diff_tree = {.root = DiffTree(&tree, tex_dump_file, ind_diff_var)};
    if (diff_tree.root == NULL) {
        DestroyTree(&tree);
        fclose(tex_dump_file);
        return ERROR_OUTPUT;
    }

    fprintf(tex_dump_file, "Получим:\n");
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_EXP);
    SaveGraphicDump(diff_tree.root);
    fprintf(tex_dump_file, "Упростим:\n");
    if (SimplifyExp(&diff_tree, ind_diff_var) == ERROR_OUTPUT) {
        DestroyTree(&tree);
        DestroyTree(&diff_tree);
        fclose(tex_dump_file);
        return ERROR_OUTPUT;
    }
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_EXP);
    CreateFLatexDump(diff_tree.root, tex_dump_file, TEX_END);

    SaveGraphicDump(diff_tree.root);

    DestroyTree(&tree);
    DestroyTree(&diff_tree);
    fclose(tex_dump_file);
    return 0;
}
