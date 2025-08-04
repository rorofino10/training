#include <stdlib.h>
#include <stdio.h>

#ifndef STACK_H
#define STACK_H

typedef struct StackNode
{
    struct StackNode *next;
    char val;
} StackNode;

typedef struct
{
    StackNode *head;
} Stack;

void append_stack(Stack *stack, char elem);
int pop_stack(Stack *stack);
void print_stack(Stack *stack);
int empty(Stack *stack);
int size(Stack *stack);
void StackInit(Stack *stack);
void StackUnload(Stack *stack);

#endif
