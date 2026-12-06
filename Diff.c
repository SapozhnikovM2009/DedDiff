#include "difflib.h"
#include <assert.h>
// TODO: cmdline
// 1. Mode select
// 2. Input file select (probably stdin by default)
// 3. Output file (probably stdout by default)
// 4. man getopt
// 5. Set variable values
// example: ./differentiator --diff -i in.expr -e explanations.pdf --var x=34 --var y=32 --diffvar x

// TODO:
// build script

// TODO:
// рекурсивный спуск

// TODO:
// sin, cos, sh, ch, th, arctg, exp...
// /0 исправь, проверка аргумента логарифма...

// поправить fprintf(stderr) ->assert, если проверяется инвариант
// NOTE: CONST ГДЕ ТЫ НЕ МЕНЯЕШЬ ПЕРЕМЕННЫЕ

// NOTE: в целом задумываться о проектировании интерфейсов до их написания


int main() {
    Tree tree = {};
    ReadPrefixFromFile(&tree, "expression.txt");
    // CreateFLatexDump(tree.root, "out.txt");

    //printf("%lg\n", CalculateTree(&tree));
    DiffTree(&tree);
    // DumpNode(tree.root);
    //PrefixOutFile(tree.root, "expression.txt");
    //
    TreeGDToNewFile(tree.root);
    //DumpNode(diff_tree.root);
    DestroyTree(&tree);
    //DestroyTree(&diff_tree);
}
