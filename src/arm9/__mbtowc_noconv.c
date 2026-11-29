typedef unsigned short wchar_t;
typedef unsigned long size_t;

// decomp: module=unk_autoload_0 addr=0x02332d5c name=__mbtowc_noconv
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
