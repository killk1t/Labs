#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix.h"
#include "io.h"
int main(void)
{
    srand(time(NULL));
    /*
    double c;
    struct Matrix a = {{1, 2, 3, 4, 5, 6}, 3, 2};
    struct Matrix op = {{81, 8, 1, 42, 4, 4}, 3, 2};
    //struct Matrix test1 = {{1}, 1, 1};
    struct Matrix result = {0};
    print_matrix(&result);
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
        
    //print_matrix(&a);
    //subtract_matrices(&op, &a, &result);
    transpose_matrix(&op, &result);
    print_matrix(&result);
    //printf("%d", read_element(a, 1, 1, &c));
    //printf("%f", c);
    return 0;
    
   struct Matrix a = {{1, 2, 3, 4, 5, 6}, 2, 3};
   struct Matrix b = {{7, 8, 9, 10, 11, 12}, 3, 2};
   struct Matrix result = {0};
   multiply_matrices(&a, &b, &result);
   print_matrix(&result);
   transpose_matrix(&a, &a);
   print_matrix(&a);
   return 0;
   */
  struct Matrix a = {};
  struct Matrix b = {};
  fill_matrix(&a, 'A');
  print_matrix(&a);
  fill_matrix(&b, 'B');
  print_matrix(&b);
}