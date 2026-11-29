// decomp: module=unk_autoload_0 addr=0x023348fc name=__must_round
#include "include/msl_decimal.h"

// Whether rounding d to digits significant digits goes up (1) or down (-1);
// an exact half rounds to even.
int __must_round(const decimal *d, int digits)
{
    const unsigned char *i = d->sig.text + digits;

    if (*i > 5)
        return 1;
    if (*i < 5)
        return -1;
    {
        const unsigned char *e = d->sig.text + d->sig.length;
        for (i++; i < e; i++)
            if (*i != 0)
                return 1;
    }
    if (d->sig.text[digits - 1] & 1)
        return 1;
    return -1;
}
