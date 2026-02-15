double pi_generator(int precision)
{
    if (precision <= 0)
    {
        return 2.0;
    }

    double result = 1.0;

    for (int i = precision; i >= 1; i--)
    {
        result = 1.0 + (i / (2.0 * i + 1.0)) * result;
    }

    return 2.0 * result;
}
