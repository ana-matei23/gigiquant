#include "liste_simplu_inlantuite.h"

void node_alloc(node_t **new_node)
{
    *new_node = (node_t *)malloc(sizeof(node_t));
    if (*new_node == NULL)
        exit(1);
    (*new_node)->next = NULL;
}

void adaugare_la_final_de_lista(node_t **head, node_t **tail, double valoare, double randament)
{
    node_t *node;
    node_alloc(&node);
    node->valoare = valoare;
    node->randament = randament;
    if (*head == NULL)
    {
        *head = *tail = node;
    }
    else
    {
        (*tail)->next = node;
        /*node are next-ul NULL din functia node_alloc*/
        *tail = node;
    }
}

/*void afisare_lista_pe_ecran(node_t *head)
{
    while (head != NULL)
    {
        printf("%lf %lf \n", head->valoare, head->randament);
        head = head->next;
    }
}*/

void free_list(node_t **head, node_t **tail)
{
    node_t *next_node;
    while(*head != NULL)
    {
        next_node = (*head)->next;
        free(*head);
        *head = next_node;
    }
    *tail = NULL;
}
