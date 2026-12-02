#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    else
    {
        printf("Чтобы использовать программу введите ./lab3 [--file <имя файла>]\n");
        return 1;
    }
}