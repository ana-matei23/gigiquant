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

void verif_alloc(const void *p)
{
    if (p == NULL)
    {
        printf("Alocare dinamica esuata!");
        exit(1);
    }
}

void build_transition_matrix(FILE *fin, graph_t *g, int N, const double *P, double p_min, double p_max, double delta)
{
    int *out_degree;
    int interv1;

    g->V = (int)floor(p_max / delta) - (int)floor(p_min / delta) + 1;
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

    interv1 = interval_id(P[0], p_min, delta);
    for (int i = 1; i < N; i++)
    {
        (g->E)++;
        int interv2 = interval_id(P[i], p_min, delta);
        out_degree[interv1]++;
        (g->T)[interv1][interv2].numerator++;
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
- fie probabilitate_crt(i) probabilitatea de a ajunge in starea i in ziua curenta;
probabilitate_ant(i) probabilitatea de a ajunge in i in ziua anterioara;
tranzitie(i, j) valoarea din matricea matricea de tranzitie de la indicii i, j
- ca sa ajung in 2 am parcurs muchia (1, 2) (am mers prin 1 SI 2) 
    => inmultire: 
    probabilitate_crt(2) = tranzitie(1, 2) * probabilitate_ant(1)
- pot ajunge in 3 din 1 SAU 2 
    => adunare: 
    probabilitate_crt(3) = tranzitie(1, 3) * probabilitate_ant(1) + tranzitie(2, 3) * probabilitate_ant(2)
*/
/*
Folosim 2 vectori separati;
- probab_source_prev_day[i] retine probabilitatea din ziua precedenta de a se ajunge la starea i;
- probab[i] retine probabilitatea de a se ajunge in starea i proaspat calculata (din ziua curenta)
de a se ajunge la starea i;
- pentru fiecare nod j, calculam probabilitatile tuturor vecinilor lui j (analog BFS)
bazandu-ne pe probabilitatea lui j din ziua precedenta si pe matricea de tranzitie
*/

void probability(FILE *fout, int nr_days, const graph_t *g, double P_start, double P_target, double p_min, double delta)
{
    fraction_t *probab_source_prev_day, *probab_dest_crt_day;
    int i;

    probab_source_prev_day = (fraction_t *)malloc(g->V * sizeof(fraction_t));
    verif_alloc(probab_source_prev_day);
    probab_dest_crt_day = (fraction_t *)malloc(g->V * sizeof(fraction_t));
    verif_alloc(probab_dest_crt_day);

    initialize_fraction_array(probab_source_prev_day, g->V);

    int interv_start = interval_id(P_start, p_min, delta);
    int interv_target = interval_id(P_target, p_min, delta);
    if (interv_start == interv_target)
        fprintf(fout, "%d\n", 1);
    else
        fprintf(fout, "%d\n", 0);

    probab_source_prev_day[interv_start].numerator = 1;
    for (i = 0; i < nr_days - 1; i++)
    {
        initialize_fraction_array(probab_dest_crt_day, g->V);
        for (int j = 0; j < g->V; j++)
            if (probab_source_prev_day[j].numerator > 0) /*cautam noduri la care s-a putut ajunge in ziua anterioara*/
            {
                for (int k = 0; k < g->V; k++)
                    if ((g->T)[j][k].numerator > 0) /*cautam vecinii*/
                    {
                        probab_dest_crt_day[k] = fraction_sum(probab_dest_crt_day[k], fraction_multiplication(probab_source_prev_day[j], (g->T)[j][k]));
                    }
            }
        print_fraction(fout, probab_dest_crt_day[interv_target]);
        if (i != nr_days - 2)
            fprintf(fout, "\n");
        for (int j = 0; j < g->V; j++)
            probab_source_prev_day[j] = probab_dest_crt_day[j];
    }
    free(probab_source_prev_day);
    free(probab_dest_crt_day);
}

void free_graph(graph_t **g)
{
    for(int i=0; i<(*g)->V; i++)
        free(((*g)->T)[i]);
    free((*g)->T);
    free(*g);
    *g = NULL;
}