#include <stdio.h>
#include "matrix.h"
#include "io.h"
void print_matrix (struct Matrix *smatrix)
{
    for (int row = 0; row <= smatrix->rows - 1; row++)
    {
        for (int column = 0; column <= smatrix->columns - 1; column++)
        {
            double value;
            read_element(smatrix, row, column, &value);
            printf("%3.2f\t", value);
            if (column == smatrix->columns - 1) printf("\n");
        }
    }
}