// decomp: module=unk_autoload_0 addr=0x02334610 name=wcscpy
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
