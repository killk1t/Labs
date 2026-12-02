#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "io.h"
#include "queue.h"

int read_line (char **line, FILE *fp)
{
    char *p, *q;
    //printf("Введите строку\n");

    int cap = 16;
    p = (char *)malloc(cap);
    if (p == NULL)
    {
        return NOT_ENOUGH_MEMORY;
    }
     
    if (fgets(p, cap, fp) == NULL) 
    {
        free(p);
        return END_OF_INPUT;
    }
    
    int len = strlen(p);
    int has_nl = (len > 0 && p[len-1] == '\n');
    if (has_nl)
    {
        p[len - 1] = '\0';
    }
    while (!has_nl)
    {
        q = (char *)realloc(p, cap * 2);
        if (q == NULL)
        {
            free(p);
            return NOT_ENOUGH_MEMORY;
        }            
        p = q;
        cap = cap * 2;
        if (fgets(p + len, cap - len, fp) == NULL) 
        {
            break;
        }
        len = strlen(p);
        has_nl = (len > 0 && p[len-1] == '\n');
        if (has_nl)
        {
            p[len - 1] = '\0';
        }
    }
    *line = p;
    return 0;
}


int save_row (char *pointer, struct Queue *queue)
{
    int i = 0, counter = 0, j = 0;
    while (pointer[j] != '\0')
    {
        if(pointer[j] == ',')
        {
            pointer[j] = '.';
        }
        j++;
    }
    while (pointer[i] != '\0')
    {
        char *end;
        if (isspace((unsigned char)pointer[i]))
        {
            i++;
            continue;
        }
        double value = strtod(pointer + i, &end);
        if (end == pointer + i)
        {
            clear_queue(queue);
            return INCORRECT_INPUT;
        }
        if (isnan(value) || isinf(value))
        {
            clear_queue(queue);
            return VALUE_TOO_BIG;
        }
        if (*end != '\0' && !isspace((unsigned char)*end))
        {
            clear_queue(queue);
            return INCORRECT_INPUT;
        }
        if(enqueue(queue, value))
        {
            clear_queue(queue);
            return NOT_ENOUGH_MEMORY;
        }
        counter += 1;
        i = end - pointer;
        
    }
    if (counter == 0)
    {
        return EMPTY_LINE;
    }
    return 0;
}
//функция, которая проверяет каждый элемент этой строки и если он нас устраивает записывает его

int add_queue_to_file(FILE *fp, struct Queue *queue)
{
    for (int i = 0; i < queue->size; i++)
    {
        double value;
        dequeue(queue, &value);
        fprintf(fp, "%.15g", value);
        if(enqueue(queue, value))
        {
            return NOT_ENOUGH_MEMORY;
        }
        if (i < (queue->size - 1))
        {
            putc(' ', fp);
        }
    }
    putc('\n', fp);
    return 0;
}


int read_yes_or_no(int *answer)
{
    printf("Продолжить работу программы (Y/N)?\n");
    while (1)
    {
        char *pointer;
        char letter;
        int pos = 0;
        int read_line_result = read_line(&pointer, stdin);
        if (read_line_result == END_OF_INPUT)
        {
            return END_OF_INPUT;
        }
        if (read_line_result == NOT_ENOUGH_MEMORY)
        {
            return NOT_ENOUGH_MEMORY;
        }
        int res = sscanf(pointer, " %c %n", &letter, &pos);
        if (res != 1 || pointer[pos] != '\0')
        {
            printf("Недопустимый ответ. Введите (Y/N)\n");
            free(pointer);
            continue;
        }
        if (letter == 'Y' || letter == 'y')
        {
            *answer = 1;
            free(pointer);
            return 0;
        }
        if (letter == 'N' || letter == 'n')
        {
            *answer = 0;
            free(pointer);
            return 0;
        }
        else
        {
            printf("Недопустимый ответ. Введите (Y/N)\n");
            free(pointer);
            continue;
        }
    }
}
