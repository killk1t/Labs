#include <stdlib.h>
#include <float.h>
#include "queue.h"
#include "io.h"
#include "sorting.h"


int straight_selection_sorting (struct Queue *queue)
{
    struct Queue sorted = {0};
    double value;
    while (queue->size != 0)
    {
        double min = DBL_MAX;
        for (int i = 0; i < queue->size; i++)
        {
            dequeue(queue, &value);
            if (value < min)
            {
                min = value;
            }
            enqueue(queue, value);
        }
        for (int j = 0; j < queue->size; j++)
        {
            dequeue(queue, &value);
            if (value == min)
            {
                if (enqueue(&sorted, value))
                {
                    clear_queue(&sorted);
                    return NOT_ENOUGH_MEMORY;
                }
            }
            else
            {
                if (enqueue(queue, value))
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
    double pivot, value;
    struct Queue smaller = {0};
    struct Queue greater = {0};
    struct Queue equal = {0};
    if (find_element(queue, (queue->size-1)/2, &pivot))
    {
        return NOT_ENOUGH_MEMORY;
    }
    while (queue->size != 0)
    {
        dequeue(queue, &value);
        if (value < pivot)
        {
            if (enqueue(&smaller, value))
            {
                clear_queues(&smaller, &equal, &greater);
                return NOT_ENOUGH_MEMORY;
            }
        }
        else if (value == pivot)
        {
            if (enqueue(&equal, value))
            {
                clear_queues(&smaller, &equal, &greater);
                return NOT_ENOUGH_MEMORY;
            }
        }
        else
        {
            if (enqueue(&greater, value))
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
        dequeue(&smaller, &value);
        if (enqueue(queue, value))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    while (equal.size != 0)
    {
        dequeue(&equal, &value);
        if (enqueue(queue, value))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    while (greater.size != 0)
    {
        dequeue(&greater, &value);
        if (enqueue(queue, value))
        {
            clear_queues(&smaller, &equal, &greater);
            return NOT_ENOUGH_MEMORY;
        }
    }
    return 0;
}
