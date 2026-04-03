#include <stdio.h>
#include <stdlib.h>

typedef struct node 
{
    double valoare;
    double randament;
    struct node *next;
} node_t;

void node_alloc(node_t **new_node);
void adaugare_la_final_de_lista(node_t **head, node_t **tail, double valoare, double randament);
void afisare_lista_pe_ecran(node_t *head);
void free_list(node_t **head, node_t **tail);