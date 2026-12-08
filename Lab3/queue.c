#include <stdlib.h>
#include "queue.h"
#include "io.h"

int enqueue(struct Queue *queue, char *text)
{
    struct Node *new_tail;
    new_tail = malloc(sizeof(struct Node));
    if (new_tail == NULL)
    {
        free(text);
        return NOT_ENOUGH_MEMORY;
    }
    new_tail->text = text;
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

int dequeue(struct Queue *queue, char **text)
{
    if (queue->head == NULL)
    {
        return QUEUE_IS_EMPTY;
    }
    *text = queue->head->text;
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
    char *garbage_text;
    while (queue->size > 0)
    {
        dequeue(queue, &garbage_text);
        free(garbage_text);
    }
    return 0;
}

int find_element(struct Queue *queue, int number, char **text)
{
    if (number < 0 || number > (queue->size - 1))
    {
        return NUMBER_OUT_OF_RANGE;
    }
    for (int counter = 0; counter < queue->size; counter++)
    {
        char *temp_text;
        if (dequeue(queue, &temp_text))
        {
            return QUEUE_IS_EMPTY;
        }
        if (counter == number)
        {
            *text = temp_text;
        }
        if (enqueue(queue, temp_text))
        {
            return NOT_ENOUGH_MEMORY;
        }
    }
    return 0;
}

