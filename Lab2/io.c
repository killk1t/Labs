#include <stdio.h>
#include "matrix.h"
#include "io.h"
void print_matrix (struct Matrix smatrix)
{
    for (int i = 0; i <= smatrix.rows - 1; i++)
    {
        for (int j = 0; j <= smatrix.columns - 1; j++)
        {
            double *p = smatrix.matrix;
            printf("%3.2f\t", *(p+i*(smatrix.columns)+j));
            if (j == smatrix.columns - 1) printf("\n");
        }
    }
}