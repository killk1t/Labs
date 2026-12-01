#ifndef IO_H
#define IO_H
#include "queue.h"
#define END_OF_INPUT 1
#define NOT_ENOUGH_MEMORY 2
#define INCORRECT_INPUT 3
#define VALUE_TOO_BIG 5
#define EMPTY_LINE 6
#define QUEUE_IS_EMPTY 7
#define NUMBER_OUT_OF_RANGE 8
int read_line(char **line);
int save_row (char *pointer, struct Queue *queue);
#endif