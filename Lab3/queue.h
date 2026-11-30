#ifndef QUEUE_H
#define QUEUE_H
struct Node 
{
    double value;
    struct Node *pointer;
};

struct Queue
{
    struct Node *head;
    struct Node *tail;
    int size;
};

int enqueue(struct Queue *queue, double value);
int dequeue(struct Queue *queue, double *value);
#endif 