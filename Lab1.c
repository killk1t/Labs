#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#define MIN_NUMBER_NUMBER 1 //При первом режиме работы пользователь должен ввести номер числа больше данного, так как нумерация чисел начинается с 1
#define MIN_NUMBER 2 //При втором режиме работы пользователь должен ввести число больше данного, так как иначе простых чисел до введённого числа нет
#define MIN_PRIME_NUMBER 1 //При третьем режиме работы пользователь должен ввести число большее данного, так как по определению простое число больше 1
#define INPUT_TOO_LONG 3
#define END_OF_INPUT 5
#define NUMBER_TOO_BIG 6
#define MAX_LINE 64


int is_prime (int n)
{
    for (int i = 2; i<=sqrt(n); i++)
    {
        if (n % i == 0) return 0;
    }
    return 1;
}


void flush (void)
{
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n');
}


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


int read_only_one_int (int *value)
{
    char line[MAX_LINE];
    int status = read_line(line, MAX_LINE);
    if (status == END_OF_INPUT) return 0;
    if (status == INPUT_TOO_LONG) return -1;
    int i = 0;
    while (line[i] != '\0')
    {
        if(line[i] == ',')
        {
            line[i] = '.';
        }
        i++;
    }
    char *end;
    double number = strtod(line, &end);
    if (line == end) return 0;
    while (*end != '\0')
    {
        if (!isspace((unsigned char)*end)) return -1;
        end++;
    }
    if (floor(number) != number) return -1;
    if (number < INT_MIN || number > INT_MAX) return NUMBER_TOO_BIG;
    *value = (int)number;
    return 1;
}


int main()
{
    
    char repeat = 'y';
    while (repeat == 'y' || repeat == 'Y')
    {
        int working_mode;
        int prime_number_number; //Номер простого числа (для первого режима работы)
        int counter = 0; //Счётчик простых чисел
        int number; //Число, введённое пользователем (для второго режима работы)
        int status; // Переменная, необходимая для проверки корректности ввода (что было введено только одно число)        
        printf("Эта программа умеет делать всякое с простыми числами.\n");
        printf("Введите натуральное число от 1 до 3 для выбора режима работы, где:\n");
        printf("1 - вывод всех простых чисел до простого числа, " 
            "номер которого введён пользователем;\n");
        printf("2 - вывод всех простых чисел до числа, введённого пользователем;\n");
        printf("3 - проверка, является ли введённое пользователем число простым.\n");
        status = read_only_one_int(&working_mode);
        if (status == 1)
        {
            switch(working_mode)
            {
                case 1:
                {
                    printf("Вы выбрали первый режим работы.\n");
                    printf("Введите номер простого числа, простые числа "
                    "до которого нужно вывести.\n");
                    status = read_only_one_int(&prime_number_number);
                    if (status == 1 && prime_number_number>MIN_NUMBER_NUMBER )
                    {
                        int i = 2;
                        printf("Номер введённого простого числа: %d\n", prime_number_number);
                        while (counter != prime_number_number-1)
                        {
                            if (is_prime(i) == 1){
                                counter++;
                                printf("Простое число №%2d: %d\n", counter, i);
                            }
                            i++;
                        }
                    }
                    else if (status == 1 && prime_number_number<=MIN_NUMBER_NUMBER)
                    {
                        printf("Простых чисел до числа с введённым номером не существует. "
                        "Нумерация простых чисел начинается с 1, "
                        "поэтому введите число большее 1.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    else if (status == -1)
                    {
                        printf("Ваш ввод некорректен, "
                        "так как вы ввели не одно число или число с плавающей запятой.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    else if(status == NUMBER_TOO_BIG)
                    {
                        printf("Число вне допустимого диапазона."
                        " Попробуйте снова с меньшим числом\n");
                    }
                    else
                    {
                        printf("Введённый номер простого числа некорректен. "
                        "Введённый номер должен быть натуральным числом\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    break;
                }
                case 2:
                {
                    printf("Вы выбрали второй режим работы.\n");
                    printf("Введите число, простые числа до которого "
                    "нужно вывести.\n");
                    status = read_only_one_int(&number);
                    if (status == 1 && number>MIN_NUMBER)
                    {
                        printf("Введённое вами число: %d\n", number);
                        printf("Простые числа до него:\n");
                        for (int i = 2; i<number; i++)
                        {
                            if (is_prime(i)==1)
                            {
                                printf("%d\n", i);
                            }
                        }
                    }
                    else if(status == 1 && number<=MIN_NUMBER)
                    {
                        printf("Введённое вами число: %d\n", number);
                        printf("До введённого вами числа нет простых чисел. "
                        "Учтите, что введённое число должно быть натуральным и большим чем 2.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    else if (status == -1)
                    {
                        printf("Ваш ввод некорректен, "
                        "так как вы ввели не одно число или число с плавающей запятой.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    else if(status == NUMBER_TOO_BIG)
                    {
                        printf("Число вне допустимого диапазона."
                        " Попробуйте снова с меньшим числом\n");
                    }
                    else
                    {
                        printf("Введённое вами число некорректно. "
                        "Учтите, что введённое число должно быть натуральным и большим чем 2.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    break;
                }
                case 3:
                {
                    printf("Вы выбрали третий режим работы.\n");
                    printf("Введите число, а программа проверит, простое ли оно.\n");
                    status = read_only_one_int(&number);
                    if (status == 1 && number > MIN_PRIME_NUMBER)
                    {
                        if (is_prime(number)==1)
                        {
                            printf("Введённое вами число является простым.\n");
                        }
                        else 
                        {
                            printf("Введённое вами число не является простым.\n");
                        }
                    }
                    else if (status == 1 && number <= MIN_PRIME_NUMBER)
                    {
                        printf("Введённое вами число не может быть простым, так "
                        "как по определению простое число больше 1.\n");
                        printf("Попробуйте ещё раз, введя число больше 1.\n");
                    }
                    else if (status == -1)
                    {
                        printf("Ваш ввод некорректен, "
                        "так как вы ввели не одно число или число с плавающей запятой.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    else if(status == NUMBER_TOO_BIG)
                    {
                        printf("Число вне допустимого диапазона."
                        " Попробуйте снова с меньшим числом\n");
                    }
                    else 
                    {
                        printf("Введённое вами число некорректно. "
                        "Учтите, что введённое число должно быть натуральным и большим чем 1.\n");
                        printf("Попробуйте ещё раз\n");
                    }
                    break;
                }
                default:
                {
                    printf("Вы ввели некорректное число для выбора режима работы. "
                    "Введённое число должно быть натуральным числом от 1 до 3.\n");
                    printf("Попробуйте ещё раз\n");
                    break;
                }
            }
        }
        else if (status == -1)
        {
            printf("Введённый вами режим работы некорректен, "
            "так как вы ввели не одно число или ввели число с плавающей запятой.\n");
            printf("Попробуйте ещё раз\n");
        }
        else if(status == NUMBER_TOO_BIG)
        {
            printf("Число вне допустимого диапазона."
            " Попробуйте снова с меньшим числом\n");
        }
        else
        {
            printf("Вы ввели некорректные символы при выборе режима работы. "
            "Необходимо ввести только одно число от 1 до 3.\n");
            printf("Попробуйте ещё раз\n");
        }

        printf("Запустить программу заново? (y/n) ");
        if (scanf(" %c", &repeat) != 1) break;
        flush();
    }
    return 0;
}
