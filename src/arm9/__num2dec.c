// decomp: module=unk_autoload_0 addr=0x02334eb4 name=__num2dec
#include "include/msl_decimal.h"

void FUN_02334dbc(decimal *d, double x);   // __num2dec_internal
void __rounddec(decimal *d, int digits);

// Converts x to f->digits significant decimal digits, as ASCII.
void __num2dec(const decform *f, double x, decimal *d)
{
    short digits = f->digits;
    int i;

    FUN_02334dbc(d, x);
    if (d->sig.text[0] > 9)     // infinity or NaN
        return;
    if (digits > SIGDIGLEN)
        digits = SIGDIGLEN;
    __rounddec(d, digits);
    while (d->sig.length < digits)
        d->sig.text[d->sig.length++] = 0;
    d->exp -= d->sig.length - 1;
    for (i = 0; i < d->sig.length; i++)
        d->sig.text[i] += '0';
}
