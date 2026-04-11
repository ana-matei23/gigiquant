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

void queue_alloc(queue_t **q)
{
    *q = (queue_t *)malloc(sizeof(queue_t));
    if (*q == NULL)
    {
        printf("Alocare dinamica nereusita!");
        exit(1);
    }
    (*q)->head = (*q)->tail = NULL;
}

void enQueue(queue_t **q, int zi, double dif_abs_piete, const char nume_piata[])
{
    queue_node_t *new_queue_node;
    queue_node_alloc(&new_queue_node);
    new_queue_node->zi = zi;
    new_queue_node->dif_abs_piete = dif_abs_piete;
    strcpy(new_queue_node->nume_piata, nume_piata);
    if (*q == NULL)
        queue_alloc(q);
    if ((*q)->head == NULL)
        (*q)->head = (*q)->tail = new_queue_node;
    else
    {
        ((*q)->tail)->next = new_queue_node;
        (*q)->tail = new_queue_node;
    }
}

void deQueue(queue_t *q)
{
    if (q != NULL)
    {
        queue_node_t *temp = q->head;
        if (q->head == NULL)
            return;
        if (q->head == q->tail)
            q->head = q->tail = NULL;
        else
            q->head = (q->head)->next;
        free(temp);
    }
}

void print_and_free_Queue(FILE *fout, queue_t **q)
{
    if (*q != NULL)
    {
        while ((*q)->head != NULL)
        {
            fprintf(fout, "ziua %d - %.2lf - %s\n", (*q)->head->zi, (*q)->head->dif_abs_piete, (*q)->head->nume_piata);
            deQueue(*q);
        }
    }
    free(*q);
    *q = NULL;
}