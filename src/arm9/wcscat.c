// decomp: module=unk_autoload_0 addr=0x0233465c name=wcscat
typedef unsigned short wchar_t;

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
