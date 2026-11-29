// decomp: module=unk_autoload_0 addr=0x023346a8 name=wcschr
typedef unsigned short wchar_t;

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
