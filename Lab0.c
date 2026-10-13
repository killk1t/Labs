#include <stdio.h>
#include <math.h>
void flush(void)
{
    int ch;
    while ((ch=getchar())!=EOF && ch!='\n');
}
int main()
{
    char repeat = 'y';
    while (repeat == 'y' || repeat == 'Y')
    {
        double a, b, c, root1, root2, Discr;
        int coef;
        printf("Введите числовые коэффициенты уравнения (a не должно быть равно нулю)\n"); 
        coef = scanf("%lf %lf %lf", &a, &b, &c);
        if ((coef == 3) && (a!=0))
        {   
            //printf("%0.2lf\n", a);
            Discr = b*b - 4*a*c;

            //printf("Дискриминант равен:\n");
            //printf("%lf/n", d);
            if (Discr>0)
            {
                root1 = (-b + sqrt(Discr))/(2*a);
                root2 = (-b - sqrt(Discr))/(2*a);
                printf("Ответ на квадратное уравнение:\n");
                printf("x1 = %lf\nx2 = %lf\n", root1, root2);
            } 
            else
            {
                if (Discr==0)
                {
                    root1 = -b/(2*a);
                    printf("Ответ на квадратное уравнение:\n");
                    printf("x1 = %3lf\n", root1);
                }
                else 
                {
                    printf("Данное уравнение не имеет решений в действительных числах\n");
                }
            }
        }   
        else
        {   
            if (a==0 && coef == 3) 
            {
                root1 = -c/b;
                printf("Ваше уравнение не квадратное, но вот его корень:\n");
                printf("%3lf\n", root1);
            }
            else 
            {
                printf("Вы ввели неправильные коэффициенты\n");
                flush();
            }
        }
        printf("Запустить программу заново? (y/n) ");
        scanf(" %c", &repeat); 
        flush();
    }
}


//Лаба вариант 2
