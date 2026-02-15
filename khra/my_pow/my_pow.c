

int my_pow(int a, unsigned long b)
{
    if (a == 0)
    {
        return b == 0 ? 1 : 0;
    }
    if (a == 1)
        return 1;
    if (a == -1)
        return b % 2 == 0 ? 1 : -1;

    int result = 1;
    int base = a;

    while (b > 0)
    {
        if (b % 2 == 1)
        {
            result *= base;
        }
        base *= base;
        b /= 2;
    }

    return result;
}
