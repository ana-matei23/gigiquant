#include "arbitraj.h"

void citireDate_piata(FILE *fin, int *pos_file, stack_node_t **s, char market_name[])
{
    /*citim numele unei piete, apoi citim din fisier numere double pana dam de numele 
    urmatoarei piete*/
    /*fscanf cu %lf asteapta un numar double, nu o litera (char); ne folosim de faptul 
    ca fscanf returneaza nr de citiri valide*/
    /*folosim pos_file pentru a memora pozitia (nr de caractere de la inceputul fisierului)
    ultimei citiri valide*/
    /*o vom folosi pentru a ne intoarce inapoi in fisier si a reciti numele pietei corespunzator*/
    double val;
    fgets(market_name, 20, fin);
    market_name[strlen(market_name)-1] = '\0';
    *pos_file = ftell(fin);
    while (fscanf(fin, " %lf ", &val) == 1)
    {
        push(s, val);
        *pos_file = ftell(fin);
    }
    fseek(fin, *pos_file, SEEK_SET);
}

void citireDateDinFisier_creareStivePreturiPiete(FILE *fin, stack_node_t **s1, stack_node_t **s2, stack_node_t **s3, char market_name1[], char market_name2[], char market_name3[])
{
    int pos_file;
    citireDate_piata(fin, &pos_file, s1, market_name1);
    citireDate_piata(fin, &pos_file, s2, market_name2);
    citireDate_piata(fin, &pos_file, s3, market_name3);
}