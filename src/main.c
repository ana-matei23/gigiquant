#include "sharpe_ratio.h"
#include <string.h>

int main(int argc, const char *argv[])
{
    FILE *fin, *fout;
    node_t *head = NULL, *tail = NULL;
    int N, len;
    fin = fopen(argv[1], "rt");
    if (fin == NULL)
        exit(1);
    fout = fopen(argv[2], "wt");
    if (fout == NULL)
        exit(1);
    len = strlen(argv[1]);
    if (argv[1][len - 4] - '0' >= 1 && argv[1][len - 4] - '0' <= 5)
    {
        double randament_mediu = citireDateDinFisier_creareListaPortofoliiCuValoareSiRandament_returnareRandamentMediu(fin, &N, &head, &tail);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(randament_mediu));
        double volatilitate = returnare_volatilitate(N, randament_mediu, head);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(volatilitate));
        double sharpe_ratio = returnare_Sharpe_ratio(randament_mediu, volatilitate);
        fprintf(fout, "%.3lf\n", trunchiere_3zecimale(sharpe_ratio));
    }
    free_list(&head, &tail);
    fclose(fin);
    fclose(fout);
    return 0;
}