#ifndef IO_H
#define IO_H
#include "matrix.h"
#define RANDOM_MIN -9
#define RANDOM_MAX 9
#define ELEMENT_MIN -1000
#define ELEMENT_MAX 1000
#define MAX_LINE 64
void print_matrix(struct Matrix *smatrix);
int read_line(char buf[], int size);
int read_int(int min, int max, int *res);
int read_size(int *rows, int *columns);
int fill_manual(struct Matrix *matrix, char name);
int fill_random(struct Matrix *matrix);
void fill_example(struct Matrix *matrix, char name);
int fill_matrix(struct Matrix *matrix, char name);
int ensure_matrix(struct Matrix *matrix, char name);
void print_menu(void);
void print_error(int status);
int choose_matrix(int *choice);
int read_yes_or_no(int *answer);
#endif
