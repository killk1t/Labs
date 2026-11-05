#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "matrix.h"
#include "io.h"



int read_line (char buf[], int size)
{
    if (fgets(buf, size, stdin) == NULL)
    {
        return END_OF_INPUT;
    }
    int len = strlen(buf);
    if (len > 0 && buf[len-1] == '\n')
    {
        return 0;
    }
    int ch, extra_text = 0;
    while((ch = getchar()) != '\n' && ch != EOF)
    {
        if (ch != '\t' && ch != ' ') extra_text = 1;
    }
    if (extra_text == 1) return INPUT_TOO_LONG;
    return 0;
}


int read_int(int min, int max, int *res)
{
    char line[MAX_LINE];
    while (1)
    {
        int number = 0;
        int pos = 0;
        int status = read_line(line, MAX_LINE);
        if (status == END_OF_INPUT) return END_OF_INPUT;
        if (status == INPUT_TOO_LONG)
        {
            printf("Ошибка: Введённая строка слишком длинная для обработки. Введите строку до %d символов включительно\n", MAX_LINE - 1);
            continue;
        }
        if (sscanf(line, " %9d %n", &number, &pos) != 1)
        {
            printf("Ошибка: Введите целое число\n");
            continue;
        }
        if (line[pos] != '\0')
        {
            printf("Ошибка: Введите одно целое число от %d до %d\n", min, max);
            continue;
        }
        if (number < min || number > max)
        {
            printf("Ошибка: Введённое число должно быть в диапазоне от %d до %d\n", min, max);
            continue;
        }
        *res = number;
        return 0;
    }
}


int read_size(int *rows, int *columns)
{
    int temp_rows = 0, temp_columns = 0;
    printf("Введите количество строк в матрице (от 1 до %d):\n", MAX_SIZE);
    if (read_int(1, MAX_SIZE, &temp_rows) == END_OF_INPUT) return END_OF_INPUT;
    printf("Введите количество столбцов в матрице (от 1 до %d):\n", MAX_SIZE);
    if (read_int(1, MAX_SIZE, &temp_columns) == END_OF_INPUT) return END_OF_INPUT;
    *rows = temp_rows;
    *columns = temp_columns;
    return 0;
}


int fill_manual(struct Matrix *matrix, char name)
{
    struct Matrix temporary;
    if (read_size(&temporary.rows, &temporary.columns) == END_OF_INPUT) return END_OF_INPUT;
    int rows = temporary.rows;
    int columns = temporary.columns;
    for (int row = 0; row <= rows - 1; row++)
    {
        for (int column = 0; column <= columns - 1; column++)
        {
            int value;
            printf("Введите элемент матрицы %c[%d][%d]:\n", name, row + 1, column + 1);
            if (read_int(ELEMENT_MIN, ELEMENT_MAX, &value) == END_OF_INPUT) return END_OF_INPUT;
            write_element(value, row, column, &temporary);
        }
    }
    *matrix = temporary;
    return 0;
}


int fill_random(struct Matrix *matrix)
{
    struct Matrix temporary;
    if (read_size(&temporary.rows, &temporary.columns) == END_OF_INPUT) return END_OF_INPUT;
    int rows = temporary.rows;
    int columns = temporary.columns;
    for (int row = 0; row <= rows - 1; row++)
    {
        for (int column = 0; column <= columns - 1; column++)
        {
            write_element(RANDOM_MIN + rand() % (RANDOM_MAX - RANDOM_MIN + 1), row, column, &temporary);
        }
    }
    *matrix = temporary;
    return 0;
}


int fill_matrix(struct Matrix *matrix, char name)
{
    int mode;
    printf("Выберите режим заполнения матрицы %c (1 - вручную, 2 - рандомными числами):\n", name);
    if (read_int(1, 2, &mode) == END_OF_INPUT) return END_OF_INPUT;
    if (mode == 1)
    {
        if (fill_manual(matrix, name) == END_OF_INPUT) return END_OF_INPUT;
    }
    else 
    {
        if (fill_random(matrix) == END_OF_INPUT) return END_OF_INPUT;
    }
    return 0;
}


int max_width(struct Matrix *smatrix)
{
    int longest_value = 0;
    for (int row = 0; row <= smatrix->rows - 1; row++)
    {
        for (int column = 0; column <= smatrix->columns - 1; column++)
        {
            double value;
            read_element(smatrix, row, column, &value);
            value = value + 0.0;
            int length = snprintf(NULL, 0, "%.0f", value);
            if (length > longest_value)
            {
                longest_value = length;
            } 
        }
    }
    return longest_value;
}


void print_matrix (struct Matrix *smatrix)
{
    int width = max_width(smatrix) + 3;
    for (int row = 0; row <= smatrix->rows - 1; row++)
    {
        for (int column = 0; column <= smatrix->columns - 1; column++)
        {
            double value;
            read_element(smatrix, row, column, &value);
            printf("%*.0f", width, value + 0.0);
            if (column == smatrix->columns - 1) printf("\n");
        }
    }
}