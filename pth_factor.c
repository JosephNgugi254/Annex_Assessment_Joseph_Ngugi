#include <stdio.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
    long x = *(const long *)a;
    long y = *(const long *)b;

    if (x < y) return -1;
    if (x > y) return 1;

    return 0;
}

long pthFactor(long n, long p)
{
    long total = 0;

    for (long i = 1; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            total++;

            if (i != n / i)
            {
                total++;
            }
        }
    }

    if (p > total)
    {
        return 0;
    }

    long *arr = malloc(total * sizeof(long));

    if (arr == NULL)
    {
        return 0;
    }

    long index = 0;

    for (long i = 1; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            arr[index++] = i;

            if (i != n / i)
            {
                arr[index++] = n / i;
            }
        }
    }

    qsort(arr, total, sizeof(long), cmp);

    long ans = arr[p - 1];

    free(arr);

    return ans;
}
