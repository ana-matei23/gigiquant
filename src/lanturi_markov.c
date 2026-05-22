#include "lanturi_markov.h"

/*
Intervalele (ale caror ID-uri vor reprezenta nodurile grafului) se construiesc astfel:
- se determina cel mai mic pret
- [min, min + delta), [min + delta, min + 2 * delta), [min + 2 * delta, min + 3 * delta) ...
- fiecarui interval ii asociez un ID, dat de acel numar din capatul stang care se
inmulteste cu delta si care va fi dat de formula: [val/delta] - [min/delta]; cum intervalele au
lungime delta, impartirea la delta va da indicele unui interval, iar scaderea cu min
ne asigura ca plecam de la indicele 0
(deci nr total de intervale si implicit de noduri pentru graf va fi [max/delta] - [min/delta] + 1;
ID-ul ultimului interval este [max/delta] - [min/delta], iar ID-ul primului interval este 0)
*/

int interval_id(double val, double p_min, double delta)
{
    int interv_val = (int)floor(val / delta);
    int interv_min = (int)floor(p_min / delta);
    return interv_val - interv_min;
}

/*
Pentru a construi matrice de tranzitie:
- intervalele din care fac parte 2 preturi din 2 zile consecutive devin "o parcurgere" a
muchiei unui graf orientat (nu muchia in sine, deoarece fizic exista o singura muchie
orientata de la interv1 la interv2, dar datele pot sugera de mai multe ori trecerea
de la interv1 la interv2 in functie de evolutia preturilor; de ex: 100, 101, 102, 101,
102; muchia 101 - 102 e parcursa de 2 ori) si numaram pentru fiecare cate "parcurgeri"
ies din interv1 si intra in interv2
- intr-un vector out_degree retin gradul exterior (tot dat de "parcurgeri", nu de
muchiile efective) al fiecarui nod; acesta va fi folosit
pentru numitorii fractiilor din matricea T
*/

void verif_alloc(void *p)
{
    if (p == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
}

void build_transition_matrix(FILE *fin, graph_t *g, int N, double *P, double p_min, double p_max, double delta)
{
    int *out_degree;
    double p_day1, p_day2;
    int interv1, interv2;

    g->V = floor(p_max / delta) - floor(p_min / delta) + 1;
    g->E = 0;

    out_degree = (int *)calloc(g->V, sizeof(int));
    verif_alloc(out_degree);

    g->T = (fraction_t **)malloc(g->V * sizeof(fraction_t *));
    verif_alloc(g->T);

    for (int i = 0; i < g->V; i++)
    {
        (g->T)[i] = (fraction_t *)malloc(g->V * sizeof(fraction_t));
        verif_alloc((g->T)[i]);
        initialize_fraction_array((g->T)[i], g->V);
    }

    p_day1 = P[0];
    interv1 = interval_id(p_day1, p_min, delta);
    for (int i = 1; i < N; i++)
    {
        (g->E)++;
        p_day2 = P[i];
        interv2 = interval_id(p_day2, p_min, delta);
        out_degree[interv1]++;
        (g->T)[interv1][interv2].numerator++;
        p_day1 = p_day2;
        interv1 = interv2;
    }
    for (int i = 0; i < g->V; i++)
        for (int j = 0; j < g->V; j++)
            if (out_degree[i] > 0)
                (g->T)[i][j].denominator = out_degree[i];
            else
                (g->T)[i][j].denominator = 1;
    free(out_degree);
}

/*
Logica probabilitatii:
- ca sa ajung in 3 am mers prin 1 SI 2 => inmultire: p(3) = p(1) * p(2)
- pot ajunge in 3 din 1 SAU 2 => adunare: p(3) = p(1) + p(2)
*/
/*
Folosim 2 vectori separati;
- P_ant[i] retine probabilitatea din ziua precedenta de a se ajunge la starea i;
- P_crt[i] retine probabilitatea de a se ajunge in starea i proaspat calculata din
noul pas al parcurgerii;
- pentru fiecare nod, calculam probabilitatile tuturor vecinilor sai (analog BFS)
bazandu-ne pe probabilitatea lui din ziua precedenta si pe matricea de tranzitie
*/
void probability(FILE *fout, int nr_days, graph_t *g, double P_start, double P_target, double p_min, double delta)
{
    fraction_t *P_ant, *P_crt;
    int i;

    P_ant = (fraction_t *)malloc(g->V * sizeof(fraction_t));
    verif_alloc(P_ant);
    P_crt = (fraction_t *)malloc(g->V * sizeof(fraction_t));
    verif_alloc(P_crt);

    initialize_fraction_array(P_ant, g->V);

    int interv_start = interval_id(P_start, p_min, delta);
    int interv_target = interval_id(P_target, p_min, delta);
    if (interv_start == interv_target)
        fprintf(fout, "%d\n", 1);
    else
        fprintf(fout, "%d\n", 0);

    P_ant[interv_start].numerator = 1;
    for (i = 0; i < nr_days - 1; i++)
    {
        initialize_fraction_array(P_crt, g->V);
        for (int j = 0; j < g->V; j++)
            if (P_ant[j].numerator > 0) /*cautam noduri la care s-a putut ajunge in ziua anterioara*/
            {
                for (int k = 0; k < g->V; k++)
                    if ((g->T)[j][k].numerator > 0) /*cautam vecinii*/
                    {
                        P_crt[k] = fraction_sum(P_crt[k], fraction_multiplication(P_ant[j], (g->T)[j][k]));
                    }
            }
        print_fraction(fout, P_crt[interv_target]);
        if (i != nr_days - 2)
            fprintf(fout, "\n");
        for (int j = 0; j < g->V; j++)
            P_ant[j] = P_crt[j];
    }
    free(P_ant);
    free(P_crt);
}

void free_graph(graph_t **g)
{
    for(int i=0; i<(*g)->V; i++)
        free(((*g)->T)[i]);
    free((*g)->T);
    free(*g);
    *g = NULL;
}