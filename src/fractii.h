#include <stdio.h>
#include <stdlib.h>

typedef struct fracion
{
    int numerator, denominator;

} fraction_t;

void initialize_fraction_array(fraction_t *F, int len);
int greatest_common_divisor(int nr1, int nr2);
void make_fraction_irreducible(fraction_t *f);
fraction_t fraction_sum(fraction_t f1, fraction_t f2);
fraction_t fraction_multiplication(fraction_t f1, fraction_t f2);
void print_fraction(FILE *fout, fraction_t f);