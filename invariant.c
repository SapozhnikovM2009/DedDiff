// void stack_push(stack_t *stk, int elem);

int main () {
    stack_push(stk, 4);
}

void stack_push(stack_t *stk, int elem) {
    if (stk->size < stk->capacity) {
        stk->data[stk->size++] = elem;
    } else {
        ...
    }
}