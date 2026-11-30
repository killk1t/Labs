#include <stdio.h>
#include "io.h"
#include "queue.h"
#include <stdlib.h>
#include <string.h>

int main()
{
    /*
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
    else if (status == 0)
    {
        printf("%s\n", pointer);
        int b = save_row(pointer);
        printf("%d\n", b);
        free(pointer);
    }
    */
    struct Queue test = {};
    enqueue(&test, 15.4);
    double test_value = test.tail->value;
    double value;
    printf("%lf\n", test_value);
    enqueue(&test, 13.4);
    test_value = test.tail->value;
    printf("%lf\n", test_value);
    dequeue(&test, &value);
    printf("%lf\n", value);
}