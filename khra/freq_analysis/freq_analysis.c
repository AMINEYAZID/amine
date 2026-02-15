
#include <stdio.h>

void freq_analysis(const char text[], const char table[])
{
    int freq[26] = { 0 };
    int unique_count = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (freq[text[i] - 'A'] == 0)
        {
            unique_count++;
        }
        freq[text[i] - 'A']++;
    }

    char chars[26] = { 0 };
    int frequencies[26] = { 0 };
    int index = 0;

    for (int i = 0; i < 26; i++)
    {
        if (freq[i] > 0)
        {
            chars[index] = 'A' + i;
            frequencies[index] = freq[i];
            index++;
        }
    }

    for (int i = 0; i < unique_count - 1; i++)
    {
        for (int j = i + 1; j < unique_count; j++)
        {
            if (frequencies[j] > frequencies[i]
                || (frequencies[j] == frequencies[i] && chars[j] < chars[i]))
            {
                int temp_freq = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp_freq;
                char temp_char = chars[i];
                chars[i] = chars[j];
                chars[j] = temp_char;
            }
        }
    }
    char mapping[26];
    for (int i = 0; i < unique_count; i++)
    {
        mapping[chars[i] - 'A'] = table[i];
    }
    for (int i = 0; i < 26; i++)
    {
        if (freq[i] > 0)
        {
            printf("%c %c\n", 'A' + i, mapping[i]);
        }
    }
}
