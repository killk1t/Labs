#include <stdio.h>
#include "matrix.h"
#include "io.h"
int main(void)
{
    struct Matrix a = {{1, 2, 3, 4, 5, 6}, 3, 2};
    int b = write_element(2.0, 2, 1, &a); 
    printf("%f", a.matrix[5]);
    return 0;
}