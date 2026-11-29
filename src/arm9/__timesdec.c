// decomp: module=unk_autoload_0 addr=0x02334a18 name=__timesdec
#include "include/msl_decimal.h"

void __dorounddecup(decimal *d, int digits);

// result = x * y, long multiplication on the digit strings.
void __timesdec(decimal *result, const decimal *x, const decimal *y)
{
    unsigned long accumulator = 0;
    unsigned char mantissa[2 * SIGDIGLEN];
    int i = x->sig.length + y->sig.length - 1;
    unsigned char *ip = mantissa + i + 1;
    unsigned char *ep = ip;

    result->sign = 0;
    for (; i > 0; --i) {
        int k = y->sig.length - 1;
        int j = i - k - 1;
        int l;
        int t;
        const unsigned char *jp, *kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }
        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = x->sig.length - j;
        if (l > t)
            l = t;
        for (; l > 0; --l, ++jp, --kp)
            accumulator += *jp * *kp;
        *--ip = (unsigned char)(accumulator % 10);
        accumulator /= 10;
    }
    result->exp = (short)(x->exp + y->exp);
    if (accumulator > 0) {
        *--ip = (unsigned char)accumulator;
        result->exp++;
    }
    for (i = 0; i < SIGDIGLEN && ip < ep; ++i, ++ip)
        result->sig.text[i] = *ip;
    result->sig.length = (unsigned char)i;
    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            unsigned char *jp = ip + 1;
            for (; jp < ep; ++jp)
                if (*jp != 0)
                    goto round;
            if ((*(ip - 1) & 1) == 0)
                return;
        }
round:
        __dorounddecup(result, result->sig.length);
    }
}
