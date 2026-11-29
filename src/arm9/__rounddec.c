// decomp: module=unk_autoload_0 addr=0x02334980 name=__rounddec
#include "include/msl_decimal.h"

int __must_round(const decimal *d, int digits);
void __dorounddecup(decimal *d, int digits);

// Rounds d to digits significant digits.
void __rounddec(decimal *d, int digits)
{
    if (digits > 0 && digits < d->sig.length) {
        int roundUp = __must_round(d, digits);
        d->sig.length = digits;
        if (roundUp >= 0)
            __dorounddecup(d, digits);
    }
}
