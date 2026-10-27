#ifndef MATRIX_H
#define MATRIX_H
#define MAX_SIZE 10
#define INDEX_OUT_OF_RANGE 1
#define MATRIX_NOT_ENTERED 2
#define SIZES_DONT_MATCH 3
#define CANT_MULTIPLY 4
struct Matrix 
{
    double matrix[MAX_SIZE*MAX_SIZE];
    int rows;
    int columns;
};

int add_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int subtract_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int multiply_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int transpose_matrix (struct Matrix matrix1);
int matrix_exponentiation (struct Matrix matrix1, int power);
int find_determinant (struct Matrix matrix1);
int write_element(double value, int row, int column, struct Matrix *smatrix);
int read_element(struct Matrix *smatrix, int row, int column, double *value);
#endif
