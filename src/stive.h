#include <stdio.h>
#include <stdlib.h>

typedef struct stack_node
{
    double val;
    struct stack_node *next;
} stack_node_t;

void stack_node_alloc(stack_node_t **new_stack_node);
int isEmpty_stack(const stack_node_t *stack_top);
void push(stack_node_t **stack_top, double val);
double top(stack_node_t *stack_top);
void pop(stack_node_t **stack_top);
void free_stack(stack_node_t **stack_top);