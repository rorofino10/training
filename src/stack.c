#include "stack.h"

void append_stack(Stack *stack, char elem)
{
    StackNode *newNode = malloc(sizeof(StackNode));
    newNode->val = elem;
    newNode->next = stack->head;
    stack->head = newNode;
}

int pop_stack(Stack *stack)
{
    int popped_val = stack->head->val;
    StackNode *oldHead = stack->head;
    stack->head = stack->head->next;
    free(oldHead);
    return popped_val;
}

void print_stack(Stack *stack)
{
    printf("[");
    for (StackNode *curr = stack->head; curr != NULL; curr = curr->next)
    {
        putchar(curr->val);
    }
    printf("]\n");
}

int empty(Stack *stack)
{
    if (stack->head != NULL)
    {
        return 0;
    }
    return 1;
}

int size(Stack *stack)
{
    int res = 0;
    for (StackNode *curr = stack->head; curr != NULL; curr = curr->next)
        res++;
    return res;
}

void StackInit(Stack *stack)
{
    stack->head = NULL;
}

void StackUnload(Stack *stack)
{
    while (!empty(stack))
    {
        pop_stack(stack);
    }
}
