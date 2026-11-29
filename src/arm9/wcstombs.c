// decomp: module=unk_autoload_0 addr=0x02332da4 name=wcstombs
typedef unsigned short wchar_t;
typedef unsigned int size_t;

#define MB_LEN_MAX 3

int wctomb(char *s, wchar_t wchar);
char *FUN_02334598(char *dst, const char *src, size_t n);  // strncpy

size_t wcstombs(char *s, const wchar_t *pwcs, size_t n)
{
    int chars_written = 0;
    int result;
    char temp[MB_LEN_MAX];
    const wchar_t *source;

    if (!s || !pwcs)
        return 0;
    source = pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = wctomb(temp, *source++);
            if ((chars_written + result) <= n) {
                FUN_02334598(s + chars_written, temp, result);
                chars_written += result;
            } else
                break;
        }
    }
    return chars_written;
}
