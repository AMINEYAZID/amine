#include <stdlib.h>
#include <unistd.h>
int main(void)
{
    if ((write(1, "Hello World!\n", 13)) != 13)
        return 1;
    return 0;
}
