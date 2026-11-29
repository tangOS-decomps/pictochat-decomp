// decomp: module=unk_autoload_0 addr=0x023349a4 name=__ull2dec
#include "include/msl_decimal.h"

// Converts an unsigned 64-bit integer to decimal digits.
void __ull2dec(decimal *result, unsigned long long val)
{
    result->sign = 0;
    result->sig.length = 0;
    for (; val != 0; val /= 10)
        result->sig.text[result->sig.length++] = val % 10;
    {
        unsigned char *i = result->sig.text;
        unsigned char *j = i + result->sig.length - 1;
        for (; i < j; i++, j--) {
            unsigned char t = *i;
            *i = *j;
            *j = t;
        }
    }
    result->exp = result->sig.length - 1;
}
