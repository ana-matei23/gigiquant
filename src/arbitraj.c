#include "arbitraj.h"

void citireDate_piata(FILE *fin, int *poz_fisier, stack_node_t **s, char nume_piata[])
{
    /*citim numele unei piete, apoi citim din fisier numere double pana dam de numele
    urmatoarei piete*/
    /*fscanf cu %lf asteapta un numar double, nu o litera (char); ne folosim de faptul
    ca fscanf returneaza nr de citiri valide*/
    /*folosim poz_fisier pentru a memora pozitia (nr de caractere de la inceputul fisierului)
    ultimei citiri valide*/
    /*o vom folosi pentru a ne intoarce inapoi in fisier si a reciti numele pietei corespunzator*/
    double val;
    fgets(nume_piata, 20, fin);
    nume_piata[strlen(nume_piata) - 1] = '\0';
    *poz_fisier = ftell(fin);
    while (fscanf(fin, " %lf ", &val) == 1)
    {
        push(s, val);
        *poz_fisier = ftell(fin);
    }
    fseek(fin, *poz_fisier, SEEK_SET);
}

void citireDateDinFisier_creareStivePreturiPiete(FILE *fin, stack_node_t **s1, stack_node_t **s2, stack_node_t **s3, char nume_piata1[], char nume_piata2[], char nume_piata3[])
{
    int poz_fisier;
    citireDate_piata(fin, &poz_fisier, s1, nume_piata1);
    citireDate_piata(fin, &poz_fisier, s2, nume_piata2);
    citireDate_piata(fin, &poz_fisier, s3, nume_piata3);
}

void creareCoada_oportunitatiArbitraj(queue_t **q, stack_node_t **s1, stack_node_t **s2, stack_node_t **s3, char nume_piata1[], char nume_piata2[], char nume_piata3[])
{
    double p1, p2, p3;
    int zi = 0;
    while (isEmpty_stack(*s1) == 0 && isEmpty_stack(*s2) == 0 && isEmpty_stack(*s3) == 0)
    {
        p1 = top(*s1);
        p2 = top(*s2);
        p3 = top(*s3);
        zi++;
        if (p1 == p2 && p2 != p3)
        {
            enQueue(q, zi, fabs(p2 - p3), nume_piata3);
        }
        else if (p1 == p3 && p3 != p2)
        {
            enQueue(q, zi, fabs(p2 - p3), nume_piata2);
        }
        else if (p2 == p3 && p3 != p1)
        {
            enQueue(q, zi, fabs(p3 - p1), nume_piata1);
        }
        pop(s1);
        pop(s2);
        pop(s3);
    }
}