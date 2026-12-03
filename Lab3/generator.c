#include <stdlib.h>
#include <stdio.h>


int main()
{
    srand(81);
    int test_sizes[] = {5000, 10000, 15000, 20000, 25000, 30000};
    for (int i = 0; i < (sizeof test_sizes / sizeof test_sizes[0]); i++)
    {
        FILE *fp;
        char name[32];
        snprintf(name, sizeof name, "tests/test_%d.txt", test_sizes[i]);
        if ((fp = fopen(name, "w")) == NULL)
        {
            return 1;
        }
        for (int j = 0; j < test_sizes[i]; j++)
        {
            double x = (double)rand() / RAND_MAX * 2000 - 1000;
            fprintf(fp, "%.15g", x);
            if (j < (test_sizes[i] - 1))
            {
                putc(' ', fp);
            }
        }
        putc('\n', fp);
        if (fclose(fp) != 0)
        {
            return 1;
        }
    }
    return 0;
}