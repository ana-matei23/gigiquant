#include "liste_simplu_inlantuite.h"
#include <math.h> /*pentru floor; la compilare se va folosi parametrul -lm*/

double citireDateDinFisier_creareListaPortofoliiCuValoareSiRandament_returnareRandamentMediu(FILE *fin, int *N, node_t **head, node_t **tail);
double returnare_volatilitate(int N, double randament_mediu, node_t *head);
double returnare_Sharpe_ratio(double randament_mediu, double volatilitate);
double trunchiere_3zecimale(double nr);