#include "sharpe_ratio.h"
#include "arbitraj.h"
#include "diversificarea_portofoliului.h"

int main(int argc, const char *argv[])
{
    FILE *fin, *fout;
    int inFile_nr, c;
    fin = fopen(argv[1], "rt");
    if (fin == NULL)
        exit(1);
    fout = fopen(argv[2], "wt");
    if (fout == NULL)
        exit(1);
    /*fisierele de intrare sunt apelate cu o cale .../in/data1.in, din care extragem cifra
    din numele fisierului de intrare (al 4-lea caracter de la dreapta la stanga)*/
    inFile_nr = argv[1][strlen(argv[1]) - 4] - '0';
    c = argv[1][strlen(argv[1]) - 5];
    if (c >= '0' && c <= '9')
        inFile_nr = (c - '0') * 10 + inFile_nr;
    if (inFile_nr >= 1 && inFile_nr <= 5)
    {
        node_t *head_list_sharpe_ratio = NULL, *tail_list_sharpe_ratio = NULL;
        int N;
        double randament_mediu = citireDateDinFisier_creareListaPortofoliiCuValoareSiRandament_returnareRandamentMediu(fin, &N, &head_list_sharpe_ratio, &tail_list_sharpe_ratio);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(randament_mediu));
        double volatilitate = returnare_volatilitate(N, randament_mediu, head_list_sharpe_ratio);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(volatilitate));
        double sharpe_ratio = returnare_Sharpe_ratio(randament_mediu, volatilitate);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(sharpe_ratio));
        free_list(&head_list_sharpe_ratio, &tail_list_sharpe_ratio);
    }
    else if (inFile_nr >= 6 && inFile_nr <= 10)
    {
        stack_node_t *s_pret_piata1, *s_pret_piata2, *s_pret_piata3;
        queue_t *q_oportunitati = NULL;
        char nume_piata1[20], nume_piata2[20], nume_piata3[20];
        s_pret_piata1 = s_pret_piata2 = s_pret_piata3 = NULL;
        citireDateDinFisier_creareStivePreturiPiete(fin, &s_pret_piata1, &s_pret_piata2, &s_pret_piata3, nume_piata1, nume_piata2, nume_piata3);
        creareCoada_oportunitatiArbitraj(&q_oportunitati, &s_pret_piata1, &s_pret_piata2, &s_pret_piata3, nume_piata1, nume_piata2, nume_piata3);
        print_and_free_Queue(fout, &q_oportunitati);
        free_stack(&s_pret_piata1);
        free_stack(&s_pret_piata2);
        free_stack(&s_pret_piata3);
    }
    else if (inFile_nr >= 11 && inFile_nr <= 15)
    {
        stock_tree_node_t *root;
        char stocks_sym[MAX_NR_STOCKS][MAX_SYM];
        int path[MAX_NR_STOCKS] = {0};
        citire_simboluri_piete_si_construire_radacina_arbore(fin, &root, stocks_sym);
        citire_valori_si_construire_arbore(fin, root, stocks_sym);
        aflare_cai_si_determinare_cai_complementare(fout, root, path, stocks_sym);
        free_tree(&root);
    }
    fclose(fin);
    fclose(fout);
    return 0;
}