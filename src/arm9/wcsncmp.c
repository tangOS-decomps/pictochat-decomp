// decomp: module=unk_autoload_0 addr=0x02334680 name=wcsncmp
typedef unsigned short wchar_t;
typedef unsigned int size_t;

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
