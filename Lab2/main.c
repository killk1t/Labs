#include <stdio.h>
#include "matrix.h"
#include "io.h"
int main(void)
{
    double c;
    struct Matrix a = {{1, 2, 3, 4, 5, 6}, 3, 2};
    int b = write_element(2.0, 2, 1, &a); // a = {1, 2, 3, 4, 5, 2}
    if (b==INDEX_OUT_OF_RANGE) 
    {
        printf("ОШИБКА:\tЭлемента матрицы с таким индексом не существует\n");
    }
    if (read_element(&a, 1, 1, &c) == INDEX_OUT_OF_RANGE)
    {
        printf("ОШИБКА:\tЭлемента матрицы с таким индексом не существует\n");
    }
    else printf("%f\n", c);
        
    print_matrix(&a);
    
    //printf("%d", read_element(a, 1, 1, &c));
    //printf("%f", c);
    return 0;
}