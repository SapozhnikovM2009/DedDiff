#include "calculatorlib.h"
#include "difflib.h"

int main() {
    Tree tree = {};


    tree.root = GetG("(x+2)^(y)$");
    //SaveGraphicDump(tree.root);
    DestroyTree(&tree);
    return 0;
}
