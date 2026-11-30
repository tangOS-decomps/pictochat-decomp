#include "include/msl_string.h"

size_t wcslen(const wchar_t *p) {
    int len = -1;
    do {
        len++;
    } while (*p++ != 0);
    return len;
}
