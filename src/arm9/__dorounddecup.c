// decomp: module=unk_autoload_0 addr=0x02334948 name=__dorounddecup
#include "include/msl_decimal.h"

// Adds one in the last kept digit of d, carrying leftwards.
void __dorounddecup(decimal *d, int digits)
{
    unsigned char *b = d->sig.text;
    unsigned char *i = b + digits - 1;

    for (;;) {
        if (*i < 9) {
            (*i)++;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i-- = 0;
    }
}
