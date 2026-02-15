#include <stdio.h>
#include <stdlib.h>

size_t my_strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
    {
        len++;
    }
    return (len);
}

size_t **point(const char *s1, const char *s2)
{
    size_t len1 = my_strlen(s1);
    size_t len2 = my_strlen(s2);
    size_t **dp = malloc((len1 + 1) * sizeof(size_t *));

    if (dp == NULL)
        return NULL;

    for (size_t i = 0; i <= len1; i++)
    {
        dp[i] = malloc((len2 + 1) * sizeof(size_t));
        if (dp[i] == NULL)
        {
            for (size_t j = 0; j < i; j++)
            {
                free(dp[j]);
            }
            free(dp);
            return NULL;
        }
    }
    return dp;
}
void destroy(size_t **dp, const char *s1)
{
    size_t len1 = my_strlen(s1);
    for (size_t i = 0; i <= len1; i++)
    {
        free(dp[i]);
    }
    free(dp);
}
size_t levenshtein(const char *s1, const char *s2)
{
    size_t len1 = my_strlen(s1);
    size_t len2 = my_strlen(s2);

    if (len1 == 0)
        return len2;
    if (len2 == 0)
        return len1;

    size_t **dp = point(s1, s2);
    if (dp == NULL)
    {
        return -1;
    }

    for (size_t i = 0; i <= len1; i++)
    {
        dp[i][0] = i;
    }
    for (size_t j = 0; j <= len2; j++)
    {
        dp[0][j] = j;
    }

    for (size_t i = 1; i <= len1; i++)
    {
        for (size_t j = 1; j <= len2; j++)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else
            {
                size_t deletion = dp[i - 1][j] + 1;
                size_t insertion = dp[i][j - 1] + 1;
                size_t substitution = dp[i - 1][j - 1] + 1;

                size_t min_val = deletion;
                if (insertion < min_val)
                    min_val = insertion;
                if (substitution < min_val)
                    min_val = substitution;

                dp[i][j] = min_val;
            }
        }
    }

    size_t result = dp[len1][len2];
    destroy(dp, s1);

    return result;
}
