#ifndef QUEUE_H
#define QUEUE_H
struct Node 
{
    char *text;
    struct Node *pointer;
};

struct Queue
{
    struct Node *head;
    struct Node *tail;
    int size;
};

int enqueue(struct Queue *queue, char *text);
int dequeue(struct Queue *queue, char **text);
int clear_queue(struct Queue *queue);
int find_element(struct Queue *queue, int number, char **text);
#endif 