#include "cozi.h"

void queue_node_alloc(queue_node_t **new_queue_node)
{
    *new_queue_node = (queue_node_t *)malloc(sizeof(queue_node_t));
    if (*new_queue_node == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
    (*new_queue_node)->next = NULL;
}

void enQueue(queue_node_t **head, queue_node_t **tail, int day, int abs_diff_markets, char market_name[])
{
    queue_node_t *new_queue_node;
    queue_node_alloc(&new_queue_node);
    new_queue_node->day = day;
    new_queue_node->abs_diff_markets = abs_diff_markets;
    strcpy(new_queue_node->market_name, market_name);
    if(*head == NULL)
        *head = *tail = new_queue_node;
    else
    {
        (*tail)->next = new_queue_node;
        *tail = new_queue_node;
    }
}

void deQueue(queue_node_t **head, queue_node_t **tail)
{
    queue_node_t *temp = *head;
    if(*head == NULL)
        return;
    if(*head == *tail)
        *head = *tail = NULL;
    else
        *head = (*head)->next;
    free(temp);
}