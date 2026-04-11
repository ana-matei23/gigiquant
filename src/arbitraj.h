#include "stive.h"
#include "cozi.h"
#include "math.h"

void citireDate_piata(FILE *fin, int *poz_fisier, stack_node_t **s, char nume_piata[]);
void citireDateDinFisier_creareStivePreturiPiete(FILE *fin, stack_node_t **s1, stack_node_t **s2, stack_node_t **s3, char nume_piata1[], char nume_piata2[], char nume_piata3[]);
void creareCoada_oportunitatiArbitraj(queue_t **q, stack_node_t **s1, stack_node_t **s2, stack_node_t **s3, char nume_piata1[], char nume_piata2[], char nume_piata3[]);