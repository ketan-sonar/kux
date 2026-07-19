#include "string.h"

size_t strlen(const char *str)
{
    size_t len = 0;
    while (str[len]) ++len;
    return len;
}

void ltoa(char *buf, size_t len, uint64_t n)
{
    char *cur = buf + len - 1;
    while (n && len) {
        int d = n % 10;
        *cur-- = d + '0';
        --len;
        n /= 10;
    }
    while (len) {
        *cur-- = ' ';
        --len;
    }
}
