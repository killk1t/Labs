#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "io.h"
#include "queue.h"
#include "sorting.h"

int main(int argc, char *argv[])
{
    struct Queue queue = {};
    char *pointer;
    int again;
    FILE *rfp;

    if (argc == 3 && !strcmp(argv[1], "--file"))
    {
        if ((rfp = fopen(argv[2], "r")) == NULL)
        {
            printf("Не удаётся открыть файл %s\n", argv[2]);
            return 1;
        }
        else
        {
            struct Queue sorted_queue = {};
            int rstatus = read_line(&pointer, rfp);
            if (rstatus == END_OF_INPUT)
            {
                printf("Файл %s пуст\n", argv[2]);
                printf("Введите ряд и попробуйте снова\n");
                fclose(rfp);
                return 1;
            }
            if (rstatus == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                fclose(rfp);
                return 1;
            }
            int rstatus_2 = save_row(pointer, &queue);
            free(pointer);
            if (rstatus_2 == INCORRECT_INPUT || rstatus_2 == VALUE_TOO_BIG || rstatus_2 == EMPTY_LINE)
            {
                printf("В файле %s содержится неправильная числовая последовательность\n", argv[2]);
                fclose(rfp);
                return 1;
            }
            if (rstatus_2 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти\n");
                fclose(rfp);
                return 1;
            }

            int rstatus_3 = read_line(&pointer, rfp);
            if (rstatus_3 == END_OF_INPUT)
            {
                printf("Файл %s имеет только одну строку\n", argv[2]);
                printf("Введите ряд и попробуйте снова\n");
                clear_queue(&queue);
                fclose(rfp);
                return 1;
            }
            if (rstatus_3 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                clear_queue(&queue);
                fclose(rfp);
                return 1;
            }
            int rstatus_4 = save_row(pointer, &sorted_queue);
            free(pointer);
            if (rstatus_4 == INCORRECT_INPUT || rstatus_4 == VALUE_TOO_BIG || rstatus_4 == EMPTY_LINE)
            {
                printf("В файле %s содержится неправильная числовая последовательность\n", argv[2]);
                clear_queue(&queue);
                fclose(rfp);
                return 1;
            }
            if (rstatus_4 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти\n");
                clear_queue(&queue);
                fclose(rfp);
                return 1;
            }
            if (read_line(&pointer, rfp) != END_OF_INPUT)
            {
                printf("В файле содержится ненужная информация (больше двух строк)\n");
                free(pointer);
                fclose(rfp);
                clear_queue(&queue);
                clear_queue(&sorted_queue);
                return 1;
            }
            add_queue_to_file(stdout, &queue);
            add_queue_to_file(stdout, &sorted_queue);
            clear_queue(&queue);
            clear_queue(&sorted_queue);
            fclose(rfp);
            return 0;
        }
    }
    else if (argc == 1)
    {
        while (1)
        {
            printf("Введите последовательность чисел через пробел\n");
            int status = read_line(&pointer, stdin);
            if (status == END_OF_INPUT)
            {
                printf("EOF: Работа программы завершена.\n");
                return 0;
            }
            if (status == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                return 1;
            }
            int status_2 = save_row(pointer, &queue);
            free(pointer);
            if (status_2 == INCORRECT_INPUT)
            {
                printf("В введённой последовательности могут быть только числа\n");
                continue;
            }
            if (status_2 == VALUE_TOO_BIG)
            {
                printf("Введённое значение слишком большое\n");
                continue;
            }
            if (status_2 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                return 1;
            }
            if (status_2 == EMPTY_LINE)
            {
                printf("Введена пустая строка. Введите последовательность чисел\n");
                continue;
            }
            FILE *fp = fopen("main.txt", "w");
            if (fp == NULL)
            {
                printf("Не удалось открыть файл\n");
                return 1;
            }
            if (add_queue_to_file(fp, &queue))
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                fclose(fp);
                return 1;
            }
            if (straight_selection_sorting(&queue))
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                fclose(fp);
                return 1;
            }
            /*
            if (quick_sorting(&queue))
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                fclose(fp);
                return 0;
            }
            */
            if (add_queue_to_file(fp, &queue))
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                fclose(fp);
                return 1;
            }
            if (ferror(fp) != 0)
            {
                printf("Ошибка при записи в файл\n");
                fclose(fp);
                return 1;
            }
            if (fclose(fp) != 0)
            {
                printf("Ошибка при записи в файл\n");
                return 1;
            }
            clear_queue(&queue);
            printf("Последовательность и её отсортированная версия успешно записались в файл main.txt\n");
            int status_3 = read_yes_or_no(&again);
            if (status_3 == END_OF_INPUT)
            {
                printf("Окончание ввода: Работа программы завершена.\n");
                return 0;
            }
            if (status_3 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти, чтобы произвести эту операцию\n");
                return 1;
            }
            if (again == 0)
            {
                printf("Работа программы завершена\n");
                return 0;
            }
        }   
    }

    else if (argc == 2 && !strcmp(argv[1], "--tests"))
    {
        struct Queue test_queue = {0};
        struct Queue test_queue_fast = {0};
        FILE *tfp;
        int test_sizes[] = {5000, 10000, 15000, 20000, 25000, 30000};
        printf("%-6s\t%12s\t%12s\n", "n", "selection", "quicksort");
        for (int i = 0; i < 6; i++)
        {
            char name[32];
            snprintf(name, sizeof name, "tests/test_%d.txt", test_sizes[i]);
            if ((tfp = fopen(name, "r")) == NULL)
            {
                printf("Тестовые файл %s не смог быть прочитан\n", name);
                return 1;
            }
            int tstatus = read_line(&pointer, tfp);
            if (tstatus == END_OF_INPUT)
            {
                printf("Тестовый файл %s пуст\n", name);
                fclose(tfp);
                return 1;
            }
            if (tstatus == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти\n");
                fclose(tfp);
                return 1;
            }
            int tstatus_2 = save_row(pointer, &test_queue);
            int tstatus_3 = save_row(pointer, &test_queue_fast);
            free(pointer);
            if (tstatus_2 == INCORRECT_INPUT || tstatus_2 == VALUE_TOO_BIG || tstatus_2 == EMPTY_LINE)
            {
                printf("В файле %s содержится неправильная числовая последовательность\n", name);
                fclose(tfp);
                return 1;
            }
            if (tstatus_2 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти\n");
                fclose(tfp);
                return 1;
            }
            if (tstatus_3 == INCORRECT_INPUT || tstatus_3 == VALUE_TOO_BIG || tstatus_3 == EMPTY_LINE)
            {
                printf("В файле %s содержится неправильная числовая последовательность\n", name);
                clear_queue(&test_queue);
                fclose(tfp);
                return 1;
            }
            if (tstatus_3 == NOT_ENOUGH_MEMORY)
            {
                printf("На вашем устройстве недостаточно памяти\n");
                clear_queue(&test_queue);
                fclose(tfp);
                return 1;
            }
            clock_t straight_selection_start = clock();
            if (straight_selection_sorting(&test_queue))
            {
                printf("На вашем устройстве недостаточно памяти\n");
                fclose(tfp);
                return 1;
            }
            clock_t straight_selection_finish = clock();
            double straight_selection_time = (double)(straight_selection_finish - straight_selection_start) * 1000000 / CLOCKS_PER_SEC;

            clock_t quicksort_start = clock();
            if (quick_sorting(&test_queue_fast))
            {
                printf("На вашем устройстве недостаточно памяти\n");
                clear_queue(&test_queue);
                fclose(tfp);
                return 1;
            }
            clock_t quicksort_finish = clock();
            double quicksort_time = (double)(quicksort_finish - quicksort_start) * 1000000 / CLOCKS_PER_SEC;
            printf("%-6d\t%12.0f\t%12.0f\n", test_sizes[i], straight_selection_time, quicksort_time);
            fclose(tfp);
            clear_queue(&test_queue);
            clear_queue(&test_queue_fast);
        }
        return 0;  
    }
    else
    {
        printf("Чтобы использовать программу введите %s [--file <имя файла> | --tests]\n", argv[0]);
        return 1;
    }
}