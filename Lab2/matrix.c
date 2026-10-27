#include <stdio.h>
#include "matrix.h"
int write_element(double value, int row, int column, struct Matrix *smatrix)
{
    double *p = smatrix->matrix;
    int rows = smatrix->rows;
    int columns = smatrix->columns;
    if (row<0 || row>rows-1) return INDEX_OUT_OF_RANGE;
    if (column<0 || column>columns-1) return INDEX_OUT_OF_RANGE;
    *(p+row*columns+column) = value;
    return 0;
}
int read_element(struct Matrix smatrix, int row, int column, double *value)
{
    int rows = smatrix.rows;
    int columns = smatrix.columns;
    if (row<0 || row>rows-1) return INDEX_OUT_OF_RANGE;
    if (column<0 || column>columns-1) return INDEX_OUT_OF_RANGE;
    *value = *(smatrix.matrix + row*columns + column);
    return 0;
}
/*
3x2
[1][2]
[3][4]row*colu
[5][6]
*/