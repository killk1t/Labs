#include <stdlib.h>
#include <stdio.h>


int main()
{
    srand(81);
    int test_sizes[] = {5000, 10000, 15000, 20000, 25000, 30000};
    for (int i = 0; i < (sizeof test_sizes / sizeof test_sizes[0]); i++)
    {
        FILE *fp;
        char name[64];
        snprintf(name, sizeof name, "tests/custom_comparison_test_%d.txt", test_sizes[i]);
        if ((fp = fopen(name, "w")) == NULL)
        {
            return 1;
        }
        int max_length = test_sizes[i] / 500;
        for (int j = 0; j < test_sizes[i]; j++)
        {
            int length = rand() % max_length + 1;
            for (int k = 0; k < length; k++)
            {
                putc('a' + rand() % 26, fp);
            }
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