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
    double det;
    int again;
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
        if (choice >= 4 && choice <= 6)
        {
            if (ensure_matrix(&a, 'A') == END_OF_INPUT || ensure_matrix(&b, 'B') == END_OF_INPUT)
            {
                printf("Окончание ввода: Работа программы завершена.\n");
                return 0;
            }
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
                struct Matrix *chosen = &a;
                char name = 'A';
                if (which == 2)
                {
                    chosen = &b;
                    name = 'B';
                }
                if (ensure_matrix(chosen, name) == END_OF_INPUT)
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
                int which, status, power;
                printf("Выберите матрицу для возведения в степень:\n");
                if (choose_matrix(&which) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                struct Matrix *chosen = &a;
                char name = 'A';
                if (which == 2)
                {
                    chosen = &b;
                    name = 'B';
                }
                if (ensure_matrix(chosen, name) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                status = matrix_check(chosen);
                if (status == 0) status = square_check(chosen);
                if (status != 0)
                {
                    print_error(status);
                    break;
                }
                printf("Введите степень, в которую вы хотите возвести матрицу (от 0 до %d)\n", MAX_POWER);
                if (read_int(0, MAX_POWER, &power) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                if (which == 1)
                {
                    status = matrix_exponentiation(&a, power, &result);
                    if (status == 0)
                    {
                        printf("Матрица A в %d степени:\n", power);
                        print_matrix(&result);
                    }
                    else
                    {
                        print_error(status);
                    }
                    
                }
                if (which == 2)
                {
                    status = matrix_exponentiation(&b, power, &result);
                    if (status == 0)
                    {
                        printf("Матрица B в %d степени:\n", power);
                        print_matrix(&result);
                    }
                    else
                    {
                        print_error(status);
                    }
                }
                break;
            }
            case 9:
            {
                int which, status;
                printf("Выберите матрицу, у которой вы хотите найти определитель:\n");
                if (choose_matrix(&which) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                struct Matrix *chosen = &a;
                char name = 'A';
                if (which == 2)
                {
                    chosen = &b;
                    name = 'B';
                }
                if (ensure_matrix(chosen, name) == END_OF_INPUT)
                {
                    printf("Окончание ввода: Работа программы завершена.\n");
                    return 0;
                }
                if (which == 1)
                {
                    status = find_determinant(&a, &det);
                    if (status == 0)
                    {
                        printf("Определитель матрицы A:\n");
                        printf("%.0f\n", det);
                    }
                    else
                    {
                        print_error(status);
                    }
                    
                }
                if (which == 2)
                {
                    status = find_determinant(&b, &det);
                    if (status == 0)
                    {
                        printf("Определитель матрицы B:\n");
                        printf("%.0f\n", det);
                    }
                    else
                    {
                        print_error(status);
                    }
                }
                break;
            }
        }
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
