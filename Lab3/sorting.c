#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "io.h"
#include "sorting.h"


int custom_comparison (char *word_1, char *word_2)
{
    size_t length_1 = strlen(word_1);
    size_t length_2 = strlen(word_2);
    if (length_1 < length_2)
    {
        return -1;
    }
    else if (length_1 == length_2)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}


int straight_selection_sorting (struct Queue *queue)
{
    struct Queue sorted = {0};
    char *word;
    while (queue->size != 0)
    {
        char *min = queue->head->text;
        for (int i = 0; i < queue->size; i++)
        {
            dequeue(queue, &word);
            if (custom_comparison(word, min) == -1)
            {
                min = word;
            }
            if (enqueue(queue, word))
            {
                clear_queue(&sorted);
                return NOT_ENOUGH_MEMORY;
            }
        }
        int count = queue->size;
        for (int j = 0; j < count; j++)
        {
            dequeue(queue, &word);
            if (custom_comparison(word, min) == 0)
            {
                if (enqueue(&sorted, word))
                {
                    clear_queue(&sorted);
                    return NOT_ENOUGH_MEMORY;
                }
            }
            else
            {
                if (enqueue(queue, word))
                {
                    clear_queue(&sorted);
                    return NOT_ENOUGH_MEMORY;
                }
            }
        }
    }
    *queue = sorted;
    return 0;
}


void clear_queues(struct Queue *smaller, struct Queue *equal, struct Queue *greater)
{
    clear_queue(smaller);
    clear_queue(equal);
    clear_queue(greater);
}


int quick_sorting (struct Queue *queue)
{
    if (queue->size <= 1)
    {
        return 0;
    }
    char *pivot, *word;
    struct Queue smaller = {0};
    struct Queue greater = {0};
    struct Queue equal = {0};
    if (find_element(queue, (queue->size-1)/2, &pivot))
    {
        return NOT_ENOUGH_MEMORY;
    }
    while (queue->size != 0)
    {
        dequeue(queue, &word);
        int comparison_result = custom_comparison(word, pivot);
        if (comparison_result == -1)
        {
            if (enqueue(&smaller, word))
            {
                clear_queues(&smaller, &equal, &greater);
                return NOT_ENOUGH_MEMORY;
            }
        }
        else if (comparison_result == 0)
        {
            if (enqueue(&equal, word))
            {
                clear_queues(&smaller, &equal, &greater);
                return NOT_ENOUGH_MEMORY;
            }
        }
        else
        {
            if (enqueue(&greater, word))
            {
                clear_queues(&smaller, &equal, &greater);
                return NOT_ENOUGH_MEMORY;
            }
        }
    }
    if (quick_sorting(&smaller))
    {
        clear_queues(&smaller, &equal, &greater);
        return NOT_ENOUGH_MEMORY;
    }
    if (quick_sorting(&greater))
    {
        clear_queues(&smaller, &equal, &greater);
        return NOT_ENOUGH_MEMORY;
    }
    while (smaller.size != 0)
    {
        dequeue(&smaller, &word);
        if (enqueue(queue, word))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    while (equal.size != 0)
    {
        dequeue(&equal, &word);
        if (enqueue(queue, word))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    while (greater.size != 0)
    {
        dequeue(&greater, &word);
        if (enqueue(queue, word))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    return 0;
}
