// flags: -O4,p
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

void FUN_02334dbc(decimal *d, double x);   // __num2dec_internal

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
