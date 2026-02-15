#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void sieve(int n)
{
    if (n <= 2)
    {
        return;
    }

    char *is_prime = calloc(n, sizeof(char));
    assert(is_prime != NULL);

    for (int i = 2; i < n; i++)
    {
        is_prime[i] = 1;
    }

    for (int i = 2; i * i < n; i++)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j < n; j += i)
            {
                is_prime[j] = 0;
            }
        }
    }

    int count = 0;
    for (int i = 2; i < n; i++)
    {
        if (is_prime[i])
        {
            count++;
        }
    }

    printf("%d\n", count);

    free(is_prime);
}
int main(void)
{
    sieve(11);
}
