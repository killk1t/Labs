#ifndef MATRIX_H
#define MATRIX_H
#define MAX_SIZE 10
#define MAX_POWER 20
#define INDEX_OUT_OF_RANGE 1
#define MATRIX_NOT_ENTERED 2
#define SIZES_DONT_MATCH 3
#define CANT_MULTIPLY 5
#define MATRIX_TOO_BIG 6
#define MATRIX_1_NOT_ENTERED 7
#define MATRIX_2_NOT_ENTERED 8
#define MATRIX_1_TOO_BIG 9
#define MATRIX_2_TOO_BIG 10
#define END_OF_INPUT 11
#define INPUT_TOO_LONG 12
#define MATRIX_NOT_SQUARE 13
#define RESULT_OVERFLOW 14
#define POWER_OUT_OF_RANGE 15

struct Matrix 
{
    double matrix[MAX_SIZE*MAX_SIZE];
    int rows;
    int columns;
};

int add_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int subtract_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int multiply_matrices (struct Matrix *matrix1, struct Matrix *matrix2, struct Matrix *result);
int transpose_matrix (struct Matrix *matrix, struct Matrix *result);
int matrix_exponentiation (struct Matrix *matrix1, int power, struct Matrix *result);
int find_determinant (struct Matrix *matrix1, double *result);
int write_element(double value, int row, int column, struct Matrix *smatrix);
int read_element(struct Matrix *smatrix, int row, int column, double *value);
int matrix_check(struct Matrix *smatrix);
int matrix_size_check(struct Matrix *matrix1, struct Matrix *matrix2);
int multiplier_check(struct Matrix *matrix1, struct Matrix *matrix2);
int square_check(struct Matrix *matrix);
#endif
