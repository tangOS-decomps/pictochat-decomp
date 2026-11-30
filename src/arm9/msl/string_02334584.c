// flags: -O4,p
#include "include/msl_string.h"

size_t strlen(const char *p) {
    int len = -1;
    int c;
    int zero = 0;
    do {
        len++;
        c = p[zero];
        p++;
    } while (c != 0);
    return len;
}

// The ROM addresses both strings through a second, always-zero index register;
// the never-advanced index i is what reproduces that.
char *strncpy(char *dst, const char *src, size_t n)
{
    char *q = dst;
    int i = 0;

    while (n != 0) {
        char *d = q;
        *q++ = src[i];
        src++;
        if (d[i] == '\0') {
            while (--n != 0)
                *q++ = '\0';
            return dst;
        }
        n--;
    }
    return dst;
}
