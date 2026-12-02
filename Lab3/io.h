#ifndef IO_H
#define IO_H
#include <stdio.h>
#include "queue.h"
#define END_OF_INPUT 1
#define NOT_ENOUGH_MEMORY 2
#define INCORRECT_INPUT 3
#define VALUE_TOO_BIG 5
#define EMPTY_LINE 6
#define QUEUE_IS_EMPTY 7
#define NUMBER_OUT_OF_RANGE 8
#define FILE_CANT_BE_OPENED 9
#define FILE_CANT_BE_CLOSED 10
int read_line (char **line, FILE *fp);
int save_row (char *pointer, struct Queue *queue);
int add_queue_to_file(FILE *fp, struct Queue *queue);
int read_yes_or_no(int *answer);
#endif