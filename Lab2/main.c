#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix.h"
#include "io.h"
int main(void)
{
    srand(time(NULL));
    struct Matrix a = {0};
    struct Matrix b = {0};
    struct Matrix result = {0};
    int choice;
    while (1)
    {
        print_menu();
        if(read_int(0, 9, &choice) == END_OF_INPUT)
        {
            printf("Окончание ввода: Работа программы завершена.\n");
            return 0;
        }
        if (choice == 0)
        {
            printf("Работа программы завершена.\n");
            return 0;
        }
        switch(choice)
        {
            case 1:
            {
                if (fill_matrix(&a, 'A') == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                break;
            }
            case 2:
            {
                if (fill_matrix(&b, 'B') == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                break;
            }
            case 3:
            {
                if (matrix_check(&a) == 0)
                {
                    printf("Матрица A:\n");
                    print_matrix(&a);
                }
                else
                {
                    printf("Матрица A не введена\n");
                }
                if (matrix_check(&b) == 0)
                {
                    printf("Матрица B:\n");
                    print_matrix(&b);
                }
                else
                {
                    printf("Матрица B не введена\n");
                }
                break;
            }
            case 4:
            {
                int status;
                status = add_matrices(&a, &b, &result);
                if (status == 0)
                {
                    printf("Результат:\n");
                    print_matrix(&result);
                }
                else
                {
                   print_error(status);
                }
                break;
            }
            case 5:
            {
                int status;
                status = subtract_matrices(&a, &b, &result);
                if (status == 0)
                {
                    printf("Результат:\n");
                    print_matrix(&result);
                }
                else
                {
                    print_error(status);
                }
                break;
            }
            case 6:
            {
                int status;
                status = multiply_matrices(&a, &b, &result);
                if (status == 0)
                {
                    printf("Результат:\n");
                    print_matrix(&result);
                }
                else
                {
                    print_error(status);
                }
                break;
            }
            case 7:
            {
                int which, status;
                printf("Выберите матрицу для транспонирования:\n");
                if (choose_matrix(&which) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                if (which == 1)
                {
                    status = transpose_matrix(&a, &result);
                    if (status == 0)
                    {
                        printf("Транспонированная матрица A:\n");
                        print_matrix(&result);
                    }
                    else
                    {
                        print_error(status);
                    }
                    
                }
                if (which == 2)
                {
                    status = transpose_matrix(&b, &result);
                    if (status == 0)
                    {
                        printf("Транспонированная матрица B:\n");
                        print_matrix(&result);
                    }
                    else
                    {
                        print_error(status);
                    }
                }
                break;
            }
            case 8:
            {
                printf("Заглушка 8\n");
                break;
            }
            case 9:
            {
                printf("Заглушка 9");
            }
        }
        int again;
        if (read_yes_or_no(&again) == END_OF_INPUT)
        {
            printf("Окончание ввода: Работа программы завершена.\n");
            return 0;
        }
        if (again == 0)
        {
            printf("Работа программы завершена.\n");
            return 0;
        }
    }
}
