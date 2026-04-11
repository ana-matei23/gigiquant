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
void queue_alloc(queue_t **q);
void enQueue(queue_t **q, int zi, double dif_abs_piete, const char nume_piata[]);
void deQueue(queue_t *q);
void print_and_free_Queue(FILE *fout, queue_t **q);
