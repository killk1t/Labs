#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
#include "queue.h"
#include "sorting.h"

int main()
{
    struct Queue queue = {};
    char *pointer;
    int again;
    while (1)
    {
        printf("Введите последовательность чисел через пробел\n");
        int status = read_line(&pointer);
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