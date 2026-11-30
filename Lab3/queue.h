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
int clear_queue(struct Queue *queue);
int find_element(struct Queue *queue, int number, double *value);
int change_element(struct Queue *queue, int number, double new_value);
#endif 