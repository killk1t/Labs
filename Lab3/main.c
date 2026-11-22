#include <stdio.h>
#include "io.h"
#include <stdlib.h>
#include <string.h>

int main()
{
    char *pointer;
    int status = read_line(&pointer);
    if (status == END_OF_INPUT)
    {
        printf("EOF");
    }
    if (status == NOT_ENOUGH_MEMORY)
    {
        printf("NOT_ENOUGH_MEMORY");
    }
    else
    {
        printf("%s\n", pointer);
        free(pointer);
    }
}