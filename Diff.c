#include <stdio.h>
#include "difflib.h"

int main() {
    Tree tree = {};
    ReadPrefixFromFile(&tree, "expression2.txt");
    CreateFLatexDump(tree.root, "out.txt");

    printf("%lg\n", CalculateTree(&tree));

    PrefixOutFile(tree.root, "expression2.txt");
    TreeGDToNewFile(tree.root);
    DestroyTree(&tree);
}
