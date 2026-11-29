// decomp: module=unk_autoload_0 addr=0x02334b20 name=__str2dec
#include "include/msl_decimal.h"

void __dorounddecup(decimal *d, int digits);

// Builds a decimal from a string of digit characters, rounding to SIGDIGLEN
// digits. The comparisons with 5 (not '5') are in the original library too.
void __str2dec(decimal *d, const char *s, short exp)
{
    int i;

    d->exp = exp;
    d->sign = 0;
    for (i = 0; i < SIGDIGLEN && *s; )
        d->sig.text[i++] = *s++ - '0';
    d->sig.length = i;
    if (*s != 0) {
        if (*s < 5)
            return;
        if (*s > 5)
            goto round;
        {
            const char *p = s + 1;
            for (; *p != 0; p++)
                if (*p != '0')
                    goto round;
            if ((d->sig.text[i - 1] & 1) == 0)
                return;
        }
round:
        __dorounddecup(d, d->sig.length);
    }
}
