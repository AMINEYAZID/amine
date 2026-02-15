#include <stdio.h>

static void solve_hanoi(unsigned n, unsigned from, unsigned to, unsigned aux)
{
    if (n == 0)
    {
        return;
    }
    solve_hanoi(n - 1, from, aux, to);
    printf("%d->%d\n", from, to);
    solve_hanoi(n - 1, aux, to, from);
}

void hanoi(unsigned n)
{
    solve_hanoi(n, 1, 3, 2);
}
