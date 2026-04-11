#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct queue_node
{
    int zi;
    double dif_abs_piete;
    char nume_piata[20];
    struct queue_node *next;
} queue_node_t;

typedef struct queue
{
    queue_node_t *head, *tail;
} queue_t;

void queue_node_alloc(queue_node_t **new_queue_node);
void enQueue(queue_node_t **head, queue_node_t **tail, int zi, double dif_abs_piete, char nume_piata[]);
void deQueue(queue_node_t **head, queue_node_t **tail);