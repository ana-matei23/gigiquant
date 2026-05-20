#include "lanturi_markov.h"

/*
Intervalele (ale caror ID-uri vor reprezenta nodurile grafului) se construiesc astfel:
- se determina cel mai mic pret
- [min, min + delta), [min + delta, min + 2 * delta), [min + 2 * delta, min + 3 * delta) ...
- fiecarui interval ii asociez un ID, dat de acel numar din capatul stang care se
inmulteste cu delta si care va fi dat de formula: (val - min)/delta
(deci nr total de intervale si implicit de noduri pentru graf va fi (max-min)/delta + 1;
ID-ul ultimului interval este (max-min)/delta, iar ID-ul primului interval este 0)
*/

int interval_id(double val, double val_min, double delta)
{
    return (val - val_min) / delta;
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
void build_transition_matrix(FILE *fin, graph_t *g, int N, double val_min, double delta)
{
    int *out_degree;
    double day1, day2;
    int interv1, interv2;
    fscanf(fin, " %lf ", &day1);
    interv1 = interval_id(day1, val_min, delta);
    for (int i = 0; i < N - 1; i++)
    {
        fscanf(fin, " %lf ", &day2);
        interv2 = interval_id(day2, val_min, delta);
        out_degree[interv1]++;
        (g->T)[interv1][interv2].numerator++;
        day1 = day2;
        interv1 = interv2;
    }
    for (int i = 0; i < g->V; i++)
        for (int j = 0; j < g->V; j++)
            (g->T)[i][j].denominator = out_degree[i];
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
void probability(int nr_days, graph_t *g, double P_start, double P_target, double val_min, double delta)
{
    fraction_t *P_ant, *P_crt;
    initialize_fraction_array(P_ant, g->V);
    int interv_start = interval_id(P_start, val_min, delta);
    int interv_target = interval_id(P_target, val_min, delta);
    P_ant[interv_start].numerator = 1;
    for (int i = 0; i < nr_days; i++)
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
        print_fraction(P_crt[interv_target]);
        for (int j = 0; j < g->V; j++)
            P_ant[j] = P_crt[j];
    }
}