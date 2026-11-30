#include "include/msl_string.h"

int __wctomb_noconv(char *ptr, char val) {
    if (ptr == 0) {
        return 0;
    }
    *ptr = val;
    return 1;
}
