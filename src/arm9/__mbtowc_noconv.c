#include "include/msl_string.h"

int __mbtowc_noconv(wchar_t *pwc, const char *s, size_t n)
{
    if (s == 0)
        return 0;
    if (n == 0)
        return -1;
    if (pwc != 0)
        *pwc = (unsigned char)*s;
    if (*s == 0)
        return 0;
    return 1;
}
