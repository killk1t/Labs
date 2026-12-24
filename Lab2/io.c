#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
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
        int status = read_line(line, MAX_LINE);
        if (status == END_OF_INPUT) return END_OF_INPUT;
        if (status == INPUT_TOO_LONG)
        {
            printf("Ошибка: Введённая строка слишком длинная для обработки. Введите строку до %d символов включительно\n", MAX_LINE - 1);
            continue;
        }
        int i = 0;
        while (line[i] != '\0')
        {
            if (line[i] == ',')
            {
                line[i] = '.';
            }
            i++;
        }
        char *end;
        double number = strtod(line, &end);
        if (end == line)
        {
            printf("Ошибка: Введите целое число\n");
            continue;
        }
        while (isspace((unsigned char)*end))
        {
            end++;
        }
        if (*end != '\0' || floor(number) != number)
        {
            printf("Ошибка: Введите одно целое число от %d до %d\n", min, max);
            continue;
        }
        if (number < min || number > max)
        {
            printf("Ошибка: Введённое число должно быть в диапазоне от %d до %d\n", min, max);
            continue;
        }
        *res = (int)number;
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


void fill_example(struct Matrix *matrix, char name)
{
    struct Matrix example_a = {{1, 2, 3, 4}, 2, 2};
    struct Matrix example_b = {{1, 1, 0, 1}, 2, 2};
    if (name == 'A') *matrix = example_a;
    else *matrix = example_b;
}


int fill_matrix(struct Matrix *matrix, char name)
{
    int mode;
    printf("Выберите режим заполнения матрицы %c (1 - вручную, 2 - рандомными числами, 3 - готовый пример):\n", name);
    if (read_int(1, 3, &mode) == END_OF_INPUT) return END_OF_INPUT;
    if (mode == 1)
    {
        if (fill_manual(matrix, name) == END_OF_INPUT) return END_OF_INPUT;
    }
    else if(mode == 2)
    {
        if (fill_random(matrix) == END_OF_INPUT) return END_OF_INPUT;
    }
    else
    {
        fill_example(matrix, name);
    }
    printf("Матрица %c:\n", name);
    print_matrix(matrix);
    return 0;
}


int ensure_matrix(struct Matrix *matrix, char name)
{
    if (matrix_check(matrix) == 0) return 0;
    printf("Матрица %c ещё не введена\n", name);
    return fill_matrix(matrix, name);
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


void print_menu(void)
{
    printf("Выберите действие:\n");
    printf("1 - Ввести или сгенерировать матрицу A\n");
    printf("2 - Ввести или сгенерировать матрицу B\n");
    printf("3 - Вывести матрицы A и B на экран\n");
    printf("4 - Сложить матрицы\n");
    printf("5 - Вычесть матрицу B из матрицы A\n");
    printf("6 - Перемножить матрицы\n");
    printf("7 - Транспонировать матрицу A или B\n");
    printf("8 - Возвести матрицу в степень\n");
    printf("9 - Найти определитель матрицы\n");
    printf("0 - Завершить программу\n");
}


void print_error(int status)
{
    switch (status)
    {
        case INDEX_OUT_OF_RANGE:
        {
            printf("Неверный номер элемента\n");
            break;
        }
        case MATRIX_NOT_ENTERED:
        {
            printf("Матрица не введена\n");
            break;
        }
        case SIZES_DONT_MATCH:
        {
            printf("Размеры матриц A и B должны совпадать\n");
            break;
        }
        case CANT_MULTIPLY:
        {
            printf("Данные матрицы невозможно перемножить\n");
            printf("Число столбцов матрицы A должно равняться числу строк матрицы B\n");
            break;
        }
        case MATRIX_TOO_BIG:
        {
            printf("Размер матрицы больше допустимого\n");
            break;
        }
        case MATRIX_1_NOT_ENTERED:
        {
            printf("Матрица A не введена\n");
            break;
        }
        case MATRIX_2_NOT_ENTERED:
        {
            printf("Матрица B не введена\n");
            break;
        }
        case MATRIX_1_TOO_BIG:
        {
            printf("Размер матрицы A больше допустимого\n");
            break;
        }
        case MATRIX_2_TOO_BIG:
        {
            printf("Размер матрицы B больше допустимого\n");
            break;
        }
        case MATRIX_NOT_SQUARE:
        {
            printf("Матрица должна быть квадратной (NxN)\n");
            break;
        }
        case RESULT_OVERFLOW:
        {
            printf("Выбранное с данной матрицей действие приведёт к переполнению\n");
            break;
        }
        case POWER_OUT_OF_RANGE:
        {
            printf("Некорректное значение для степени\n");
            printf("Степень должна быть от 0 до %d\n", MAX_POWER);
            break;
        }
        default:
        {
            printf("Неизвестная ошибка (код %d)\n", status);
        }
    }
}


int choose_matrix(int *choice)
{
    printf("1 - A, 2 - B\n");
    if (read_int(1, 2, choice) == END_OF_INPUT)
    {
        return END_OF_INPUT;
    }
    return 0;
}


int read_yes_or_no(int *answer)
{
    printf("Продолжить работу программы (Y/N)?\n");
    while (1)
    {
        char buffer[MAX_LINE];
        char letter;
        int pos = 0;
        int read_line_result = read_line(buffer, MAX_LINE);
        if (read_line_result == END_OF_INPUT)
        {
            return END_OF_INPUT;
        }
        if (read_line_result == INPUT_TOO_LONG)
        {
            printf("Недопустимый ответ. Введите (Y/N)\n");
            continue;
        }
        int res = sscanf(buffer, " %c %n", &letter, &pos);
        if (res != 1 || buffer[pos] != '\0')
        {
            printf("Недопустимый ответ. Введите (Y/N)\n");
            continue;
        }
        if (letter == 'Y' || letter == 'y')
        {
            *answer = 1;
            return 0;
        }
        if (letter == 'N' || letter == 'n')
        {
            *answer = 0;
            return 0;
        }
        else
        {
            printf("Недопустимый ответ. Введите (Y/N)\n");
            continue;
        }
    }
}
