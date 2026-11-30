// flags: -O4,p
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

int __wctomb_noconv(char *ptr, char val) {
    if (ptr == 0) {
        return 0;
    }
    *ptr = val;
    return 1;
}

typedef struct _loc_ctype_cmpt {
    void *decode_mb;
    int (*encode_wc)(char *s, wchar_t wchar);
} _loc_ctype_cmpt;

struct __locale {
    char unk_00[8];
    _loc_ctype_cmpt *ctype_cmpt_ptr;
};

extern struct __locale G_02369e9c;     // _current_locale

int wctomb(char *s, wchar_t wchar)
{
    return G_02369e9c.ctype_cmpt_ptr->encode_wc(s, wchar);
}

#define MB_LEN_MAX 3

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
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else
                break;
        }
    }
    return chars_written;
}
