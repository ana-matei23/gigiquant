#include "sharpe_ratio.h"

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