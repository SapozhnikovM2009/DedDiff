#include <stdio.h>

typedef struct {
    int a;
    char c;
}test;

void Print(test *t);

int main() {
    test t = {4, 'x'};
    Print(&t);
}

void Print(test *t) {
    printf("%d %c\n", t->a, t->c);
}
