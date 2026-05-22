#include "fractii.h"

void initialize_fraction_array(fraction_t *F, int len)
{
    for (int j = 0; j < len; j++)
    {
        F[j].numerator = 0;
        F[j].denominator = 1;
    }
}

int greatest_common_divisor(int nr1, int nr2)
{
    while (nr2 != 0)
    {
        int rest = nr1 % nr2;
        nr1 = nr2;
        nr2 = rest;
    }
    return nr1;
}

void make_fraction_irreducible(fraction_t *f)
{
    int gcd = greatest_common_divisor((*f).numerator, (*f).denominator);
    (*f).numerator /= gcd;
    (*f).denominator /= gcd;
}

fraction_t fraction_sum(fraction_t f1, fraction_t f2)
{
    fraction_t rez;
    if (f1.denominator == f2.denominator)
    {
        rez.numerator = f1.numerator + f2.numerator;
        rez.denominator = f1.denominator;
    }
    else
    {
        rez.numerator = f1.numerator * f2.denominator + f2.numerator * f1.denominator;
        rez.denominator = f1.denominator * f2.denominator;
    }
    make_fraction_irreducible(&rez);
    return rez;
}

fraction_t fraction_multiplication(fraction_t f1, fraction_t f2)
{
    fraction_t rez;
    rez.numerator = f1.numerator * f2.numerator;
    rez.denominator = f1.denominator * f2.denominator;
    make_fraction_irreducible(&rez);
    return rez;
}

void print_fraction(FILE *fout, fraction_t f)
{
    if (f.denominator == 1)
        fprintf(fout, "%d", f.numerator);
    else
        fprintf(fout, "%d/%d", f.numerator, f.denominator);
}