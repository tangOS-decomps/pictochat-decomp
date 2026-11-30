#include "include/msl_string.h"

wchar_t *wcscpy(wchar_t *dst, const wchar_t *src)
{
    wchar_t *q = dst;

    for (;;) {
        wchar_t *d = q++;
        *d = *src++;
        if (*d == 0)
            break;
    }
    return dst;
}
