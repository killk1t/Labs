#include <stdlib.h>
#include "queue.h"
#include "io.h"

int enqueue(struct Queue *queue, double value)
{
    struct Node *new_tail;
    new_tail = malloc(sizeof(struct Node));
    if (new_tail == NULL)
    {
        return NOT_ENOUGH_MEMORY;
    }
    new_tail->value = value;
    new_tail->pointer = NULL;
    queue->size += 1;
    if (queue->tail == NULL)
    {
        queue->tail = new_tail;
        queue->head = new_tail;
    }
    else
    {
        queue->tail->pointer = new_tail;
        queue->tail = new_tail;
    }
    return 0;
}

int dequeue(struct Queue *queue, double *value)
{
    if (queue->head == NULL)
    {
        return QUEUE_IS_EMPTY;
    }
    *value = queue->head->value;
    struct Node *temp = queue->head->pointer;
    free(queue->head);
    queue->head = temp;
    queue->size -= 1;
    if (queue->size == 0)
    {
        queue->tail = temp;
    }
    return 0;
}

int clear_queue(struct Queue *queue)
{
    double garbage;
    while (queue->size > 0)
    {
        dequeue(queue, &garbage);
    }
    return 0;
}

int find_element(struct Queue *queue, int number, double *value)
{
    if (number < 0 || number > (queue->size - 1))
    {
        return NUMBER_OUT_OF_RANGE;
    }
    for (int counter = 0; counter < queue->size; counter++)
    {
        double temp_value;
        if (dequeue(queue, &temp_value))
        {
            return QUEUE_IS_EMPTY;
        }
        if (counter == number)
        {
            *value = temp_value;
        }
        if (enqueue(queue, temp_value))
        {
            return NOT_ENOUGH_MEMORY;
        }
    }
    return 0;
}

int change_element(struct Queue *queue, int number, double new_value)
{
    if (number < 0 || number > (queue->size - 1))
    {
        return NUMBER_OUT_OF_RANGE;
    }
    for (int counter = 0; counter < queue->size; counter++)
    {
        double temp_value;
        if (dequeue(queue, &temp_value))
        {
            return QUEUE_IS_EMPTY;
        }
        if (counter == number)
        {
            temp_value = new_value;
        }
        if (enqueue(queue, temp_value))
        {
            return NOT_ENOUGH_MEMORY;
        }
    }
    return 0;
}
