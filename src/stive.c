#include "stive.h"

void stack_node_alloc(stack_node_t **new_stack_node)
{
    *new_stack_node = (stack_node_t *)malloc(sizeof(stack_node_t));
    if (*new_stack_node == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
    (*new_stack_node)->next = NULL;
}

int isEmpty_stack(const stack_node_t *stack_top)
{
    if (stack_top == NULL)
        return 1;
    else
        return 0;
}

void push(stack_node_t **stack_top, double val)
{
    stack_node_t *new_stack_node;
    stack_node_alloc(&new_stack_node);
    new_stack_node->val = val;
    if (isEmpty_stack(*stack_top) == 1)
        *stack_top = new_stack_node;
    else
    {
        new_stack_node->next = *stack_top;
        *stack_top = new_stack_node;
    }
}

double top(stack_node_t *stack_top)
{
    if (isEmpty_stack(stack_top) == 0)
        return stack_top->val;
    else
        return -1.0;
}

void pop(stack_node_t **stack_top)
{
    stack_node_t *temp;
    if (isEmpty_stack(*stack_top) == 1)
        return;
    temp = *stack_top;
    *stack_top = (*stack_top)->next;
    free(temp);
}

void free_stack(stack_node_t **stack_top)
{
    while (*stack_top != NULL)
    {
        stack_node_t *temp = *stack_top;
        *stack_top = (*stack_top)->next;
        free(temp);
    }
    *stack_top = NULL;
}