#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"

int read_line (char **line)
{
    char *p, *q;
    //printf("Введите строку\n");

    int cap = 16;
    p = (char *)malloc(cap);
    if (p == NULL)
    {
        return NOT_ENOUGH_MEMORY;
    }
     
    if (fgets(p, cap, stdin) == NULL) 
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
        if (fgets(p + len, cap - len, stdin) == NULL) 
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

//функция, которая проверяет каждый элемент этой строки и если он нас устраивает записывает его