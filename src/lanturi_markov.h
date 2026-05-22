#include "fractii.h"
#include <math.h>

typedef struct graph
{
    int E, V;
    fraction_t **T;
} graph_t;

int interval_id(double val, double p_min, double delta);
void verif_alloc(const void *p);
void build_transition_matrix(FILE *fin, graph_t *g, int N, const double *P, double p_min, double p_max, double delta);
void probability(FILE *fout, int nr_days, const graph_t *g, double P_start, double P_target, double p_min, double delta);
void free_graph(graph_t **g);
