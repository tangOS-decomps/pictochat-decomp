// flags: -O4,p
#include "include/msl_string.h"

size_t wcslen(const wchar_t *p) {
    int len = -1;
    do {
        len++;
    } while (*p++ != 0);
    return len;
}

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

wchar_t *wcsncpy(wchar_t *dst, const wchar_t *src, size_t n)
{
    wchar_t *q = dst;

    while (n != 0) {
        wchar_t *d = q;
        *q++ = *src++;
        if (*d == 0) {
            while (--n != 0)
                *q++ = 0;
            return dst;
        }
        n--;
    }
    return dst;
}

wchar_t *wcscat(wchar_t *dst, const wchar_t *src)
{
    wchar_t *q = dst;

    while (*q++ != 0)
        ;
    q--;
    for (;;) {
        wchar_t *d = q++;
        *d = *src++;
        if (*d == 0)
            break;
    }
    return dst;
}

int wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n)
{
    for (; n != 0; n--) {
        wchar_t c2 = *s2++;
        wchar_t c1 = *s1++;
        if (c1 != c2)
            return c1 - c2;
        if (c1 == 0)
            break;
    }
    return 0;
}

wchar_t *wcschr(const wchar_t *s, wchar_t c)
{
    const wchar_t *p = s;
    wchar_t ch = *p++;

    while (ch != 0) {
        if (ch == c)
            return (wchar_t *)(p - 1);
        ch = *p++;
    }
    return c != 0 ? 0 : (wchar_t *)(p - 1);
}
