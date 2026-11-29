// decomp: module=unk_autoload_0 addr=0x02334628 name=wcsncpy
typedef unsigned short wchar_t;
typedef unsigned int size_t;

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
