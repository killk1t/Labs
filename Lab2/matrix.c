#include "matrix.h"
#include <stdio.h>
#include <math.h>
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

int read_element(struct Matrix *smatrix, int row, int column, double *value)
{
    int rows = smatrix->rows;
    int columns = smatrix->columns;
    if (row<0 || row>rows-1) return INDEX_OUT_OF_RANGE;
    if (column<0 || column>columns-1) return INDEX_OUT_OF_RANGE;
    *value = *(smatrix->matrix + row*columns + column);
    return 0;
}

int matrix_check(struct Matrix *smatrix)
{
    if (smatrix->rows < 1 || smatrix->columns < 1) return MATRIX_NOT_ENTERED;
    else if (smatrix->rows > MAX_SIZE || smatrix->columns > MAX_SIZE) return MATRIX_TOO_BIG;
    return 0;
}

int matrix_size_check(struct Matrix *matrix1, struct Matrix *matrix2)
{
    if (matrix1->rows != matrix2->rows || matrix1->columns != matrix2->columns) return SIZES_DONT_MATCH;
    return 0;
}

int multiplier_check(struct Matrix *matrix1, struct Matrix *matrix2)
{
    if (matrix1->columns != matrix2->rows) return CANT_MULTIPLY;
    return 0;
}

int square_check(struct Matrix *matrix)
{
    if (matrix->rows != matrix->columns) return MATRIX_NOT_SQUARE;
    return 0;
}

int add_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result)
{
    if (matrix_check(matrix1) == MATRIX_NOT_ENTERED) return MATRIX_1_NOT_ENTERED;
    if (matrix_check(matrix2) == MATRIX_NOT_ENTERED) return MATRIX_2_NOT_ENTERED;
    if (matrix_check(matrix1) == MATRIX_TOO_BIG) return MATRIX_1_TOO_BIG;
    if (matrix_check(matrix2) == MATRIX_TOO_BIG) return MATRIX_2_TOO_BIG;
    if (matrix_size_check(matrix1, matrix2) == SIZES_DONT_MATCH) return SIZES_DONT_MATCH;
    int rows = matrix1->rows;
    int columns = matrix1->columns;
    result->rows = rows;
    result->columns = columns;
    for (int row = 0; row <= rows - 1; row++)
    {
        for (int column = 0; column <= columns - 1; column++)
        {
            double value1, value2;
            read_element(matrix1, row, column, &value1);
            read_element(matrix2, row, column, &value2);
            write_element(value1+value2, row, column, result);
        }
    }
    return 0;
}

int subtract_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result)
{
    if (matrix_check(matrix1) == MATRIX_NOT_ENTERED) return MATRIX_1_NOT_ENTERED;
    if (matrix_check(matrix2) == MATRIX_NOT_ENTERED) return MATRIX_2_NOT_ENTERED;
    if (matrix_check(matrix1) == MATRIX_TOO_BIG) return MATRIX_1_TOO_BIG;
    if (matrix_check(matrix2) == MATRIX_TOO_BIG) return MATRIX_2_TOO_BIG;
    if (matrix_size_check(matrix1, matrix2) == SIZES_DONT_MATCH) return SIZES_DONT_MATCH;
    int rows = matrix1->rows;
    int columns = matrix1->columns;
    result->rows = rows;
    result->columns = columns;
    for (int row = 0; row <= rows - 1; row++)
    {
        for (int column = 0; column <= columns - 1; column++)
        {
            double value1, value2;
            read_element(matrix1, row, column, &value1);
            read_element(matrix2, row, column, &value2);
            write_element(value1-value2, row, column, result);
        }
    }
    return 0;
}

int transpose_matrix (struct Matrix *matrix, struct Matrix *result)
{
    int check = matrix_check(matrix);
    if (check == MATRIX_NOT_ENTERED) return MATRIX_NOT_ENTERED;
    if (check == MATRIX_TOO_BIG) return MATRIX_TOO_BIG;
    struct Matrix temporary;
    int rows = matrix->rows;
    int columns = matrix->columns;
    temporary.rows = columns;
    temporary.columns = rows;
    for (int row = 0; row <= columns - 1; row++)
    {
        for (int column = 0; column <= rows - 1; column++)
        {
            double value;
            read_element(matrix, column, row, &value);
            write_element(value, row, column, &temporary);
        }
    }
    *result = temporary;
    return 0;
}

int multiply_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result)
{
    int check1 = matrix_check(matrix1);
    int check2 = matrix_check(matrix2);
    if (check1 == MATRIX_NOT_ENTERED) return MATRIX_1_NOT_ENTERED;
    if (check2 == MATRIX_NOT_ENTERED) return MATRIX_2_NOT_ENTERED;
    if (check1 == MATRIX_TOO_BIG) return MATRIX_1_TOO_BIG;
    if (check2 == MATRIX_TOO_BIG) return MATRIX_2_TOO_BIG;
    if (multiplier_check(matrix1, matrix2) == CANT_MULTIPLY) return CANT_MULTIPLY;
    struct Matrix temporary;
    int rows = matrix1->rows;
    int columns = matrix2->columns;
    int counter = matrix1->columns;
    temporary.rows = rows;
    temporary.columns = columns;
    for (int row = 0; row <= rows - 1; row++)
    {
        for (int column = 0; column <= columns - 1; column++)
        {
            double value = 0.0;
            for (int count = 0; count <= counter - 1; count++)
            {
                double value1;
                double value2;
                read_element(matrix1, row, count, &value1);
                read_element(matrix2, count, column, &value2);
                value += (value1 * value2);
            }
            if (isfinite(value) == 0)
            {
                return RESULT_OVERFLOW;
            }
            write_element(value, row, column, &temporary);
        }
    }
    *result = temporary;
    return 0;
}

double determinant_recursive(struct Matrix *matrix)
{
    int rows = matrix->rows;
    int columns = matrix->columns;
    double sum = 0.0;
    double sign = 1.0;
    if (rows == 2)
    {
        sum = (matrix->matrix[0] * matrix->matrix[3]) - (matrix->matrix[1] * matrix->matrix[2]);
        return sum;
    }
    if (rows == 1)
    {
        sum = matrix->matrix[0];
        return sum;
    }
    for (int column = 0; column <= columns - 1; column++)
    {
        double element = matrix->matrix[column];
        struct Matrix minor;
        minor.rows = columns - 1;
        minor.columns = columns - 1;
        for (int row = 1; row <= rows - 1; row++)
        {
            int minor_row = row - 1;
            int minor_column = 0;
            for (int k = 0; k <= columns - 1; k++)
            {
                if (k == column)
                {
                    continue;
                }
                double value;
                read_element(matrix, row, k, &value);
                write_element(value, minor_row, minor_column, &minor); 
                minor_column += 1;
            }
        }
        sum += sign * element * determinant_recursive(&minor);
        sign = -sign;
    }
    return sum;
}

int find_determinant (struct Matrix *matrix, double *result)
{
    int check = matrix_check(matrix);
    if (check == MATRIX_NOT_ENTERED) return MATRIX_NOT_ENTERED;
    if (check == MATRIX_TOO_BIG) return MATRIX_TOO_BIG;
    int rows = matrix->rows;
    int columns = matrix->columns;
    if (rows != columns) return MATRIX_NOT_SQUARE;
    double sum = determinant_recursive(matrix);
    if (isfinite(sum) == 0) return RESULT_OVERFLOW;
    *result = sum + 0.0;
    return 0;
}

int matrix_exponentiation (struct Matrix *matrix, int power, struct Matrix *result)
{
    int check = matrix_check(matrix);
    if (check == MATRIX_NOT_ENTERED) return MATRIX_NOT_ENTERED;
    if (check == MATRIX_TOO_BIG) return MATRIX_TOO_BIG;
    if (power < 0 || power > MAX_POWER) return POWER_OUT_OF_RANGE;
    if (matrix->rows != matrix->columns) return MATRIX_NOT_SQUARE;
    struct Matrix temporary;
    int rows = matrix->rows;
    int columns = matrix->columns;
    temporary.rows = rows;
    temporary.columns = columns;
    for (int i = 0; i <= rows - 1; i++)
    {
        for (int j = 0; j <= columns - 1; j++)
        {
            if (i == j)
            {
                write_element(1.0, i, j, &temporary);
            }
            else
            {
                write_element(0.0, i, j, &temporary);
            }
        }
    }
    for (int i = 1; i <= power; i++)
    {
        if (multiply_matrices(matrix, &temporary, &temporary) == RESULT_OVERFLOW) return RESULT_OVERFLOW;
    }
    *result = temporary;
    return 0;
}

