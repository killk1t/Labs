#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
#include "queue.h"
#include "sorting.h"

int main()
{
    struct Queue test = {};
    double test_value;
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
        int b = save_row(pointer, &test);
        printf("%d\n", b);
        free(pointer);
        dequeue(&test, &test_value);
        printf("%lf\n", test_value);
    }
    add_queue_to_file(stdout, &test);
    /*
    struct Queue test = {};
    enqueue(&test, 15.4);
    enqueue(&test, 13.4);
    enqueue(&test, 4343334);
    double value;
    double test_tail = test.tail->value;
    double test_head = test.head->value;
    printf("%lf\n", test_tail);
    printf("%lf\n", test_head);
    dequeue(&test, &value);
    printf("%lf\n", value);
    int a = clear_queue(&test);
    printf("%d\n", a);
    double second_value;
    find_element(&test, 1, &second_value);
    printf("%lf\n", second_value);
    change_element(&test, 1, 81);
    find_element(&test, 1, &second_value);
    printf("%lf\n", second_value);
    int a = quick_sorting(&test);
    printf("%d\n", a);
    find_element(&test, 1, &second_value);
    printf("%lf\n", second_value);
    */
}