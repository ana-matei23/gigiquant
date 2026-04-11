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

void enQueue(queue_node_t **head, queue_node_t **tail, int zi, double dif_abs_piete, char nume_piata[])
{
    queue_node_t *new_queue_node;
    queue_node_alloc(&new_queue_node);
    new_queue_node->zi = zi;
    new_queue_node->dif_abs_piete = dif_abs_piete;
    strcpy(new_queue_node->nume_piata, nume_piata);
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