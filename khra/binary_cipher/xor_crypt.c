
#include <stddef.h>

void my_xor_crypt(void *data, size_t data_len, const void *key, size_t key_len)
{
    unsigned char *data_bytes = data;
    const unsigned char *key_bytes = key;

    if (key_len == 0 || data_len == 0)
        return;

    for (size_t i = 0; i < data_len; i++)
    {
        data_bytes[i] ^= key_bytes[i % key_len];
    }
}
