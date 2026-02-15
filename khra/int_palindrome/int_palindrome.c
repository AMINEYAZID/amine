int int_palindrome(int n)
{
    if (n < 0)
    {
        return 0;
    }

    if (n == 0)
    {
        return 1;
    }

    int original = n;
    int reversed = 0;

    while (n > 0)
    {
        int digit = n % 10;

        if (reversed > (2147483647 - digit) / 10)
        {
            return 0;
        }

        reversed = reversed * 10 + digit;
        n = n / 10;
    }

    return (original == reversed);
}
