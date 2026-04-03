#include "liste_simplu_inlantuite.h"
#include <math.h> /*pentru floor; la compilare se va folosi parametrul -lm*/

double citireDateDinFisier_creareListaPortofoliiCuValoareSiRandament_returnareRandamentMediu(FILE *fin, int *N, node_t **head, node_t **tail)
{
    int i;
    double val_crt, val_ant, randament_mediu = 0;
    fscanf(fin, "%d", N);
    /*cititm prima valoare separat pentru a initializa val_ant*/
    fscanf(fin, "%lf", &val_ant);
    /*adaugam primul portofoliu separat; el nu are o valoare valida la randament*/
    adaugare_la_final_de_lista(head, tail, val_ant, 0);
    for (i = 1; i < *N; i++)
    {
        fscanf(fin, "%lf", &val_crt);
        double randament = (val_crt - val_ant) / val_ant;
        adaugare_la_final_de_lista(head, tail, val_crt, randament);
        randament_mediu = randament_mediu + randament;
        val_ant = val_crt;
    }
    randament_mediu = randament_mediu / (*N - 1);
    return randament_mediu;
}

double returnare_volatilitate(int N, double randament_mediu, node_t *head)
{
    double sigma = 0;
    /*sarim peste primul portofoliu*/
    head = head->next;
    while (head != NULL)
    {
        double Rt = head->randament;
        sigma = sigma + (Rt - randament_mediu) * (Rt - randament_mediu);
        head = head->next;
    }
    sigma = sqrt(sigma / (N - 1));
    return sigma;
}

double returnare_Sharpe_ratio(double randament_mediu, double volatilitate)
{
    return randament_mediu / volatilitate;
}

double trunchiere_3zecimale(double nr)
{
    int negativ = 0;
    if (nr < 0)
    {
        negativ = 1;
        nr = (-1) * (nr);
    }
    nr = (nr) * 1000;
    nr = floor(nr);
    nr = (nr) / 1000;
    if (negativ == 1)
        nr = (-1) * (nr);
    return nr;
}

int main(int argc, const char *argv[])
{
    FILE *fin, *fout;
    node_t *head = NULL, *tail = NULL;
    int N;
    double randament_mediu, volatilitate, sharpe_ratio;
    fin = fopen(argv[1], "rt");
    if (fin == NULL)
        exit(1);
    fout = fopen(argv[2], "wt");
    if (fout == NULL)
        exit(1);
    randament_mediu = citireDateDinFisier_creareListaPortofoliiCuValoareSiRandament_returnareRandamentMediu(fin, &N, &head, &tail);
    fprintf(fout, "%.3lf\n", trunchiere_3zecimale(randament_mediu));
    volatilitate = returnare_volatilitate(N, randament_mediu, head);
    fprintf(fout, "%.3lf\n", trunchiere_3zecimale(volatilitate));
    sharpe_ratio = returnare_Sharpe_ratio(randament_mediu, volatilitate);
    fprintf(fout, "%.3lf\n", trunchiere_3zecimale(sharpe_ratio));
    free_list(&head, &tail);
    fclose(fin);
    fclose(fout);
    return 0;
}