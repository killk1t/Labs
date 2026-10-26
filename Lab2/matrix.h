#ifndef MAX_SIZE
#define MAX_SIZE 10
#endif
int adding_matrixes (struct matrix1, struct matrix2);
int subtracting_matrixes (struct matrix1, struct matrix2);
int multiplying_matrixes (struct matrix1, struct matrix2);
int matrix_transpose (struct matrix1);
int matrix_exponentiation (struct matrix1, int power);
int finding_determinant (struct matrix1);
struct Matrix 
{
    double matrix[MAX_SIZE*MAX_SIZE];
    int rows;
    int columns;
};

