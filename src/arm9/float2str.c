#include "include/msl_printf.h"
#include "include/msl_decimal.h"

// The library's strcpy of a short literal compiles to an inlined
// byte-wise block copy of the whole literal, terminator included.
typedef struct { char text[4]; } Literal4;
typedef struct { char text[5]; } Literal5;

static inline void copy_literal4(char *dst, const char *src) { *(Literal4 *)dst = *(const Literal4 *)src; }
static inline void copy_literal5(char *dst, const char *src) { *(Literal5 *)dst = *(const Literal5 *)src; }

extern const unsigned short G_0233a154[];   // __ctype_map
static inline int isupper(int c) { return (c < 0 || c >= 0x80) ? 0 : (G_0233a154[c] & 0x200); }

void __num2dec(const decform *f, double x, decimal *d);
void round_decimal(decimal *dec, int new_length);

// MSL printf: formats a double for %e %E %f %F %g %G, written backwards
// from buff. Returns the first character, or NULL if it would not fit.
// Matches on mwccarm 2.0/sp2p2 and later only.
// decomp: module=unk_autoload_0 addr=0x02333a38 name=float2str
char *float2str(double num, char *buff, print_format format)
{
    decimal dec;
    decform form;
    char *p;
    char *q;
    int n, digits, sign;
    int int_digits, frac_digits;

    if (format.precision > max_width)
        return 0;

    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, num, &dec);

    p = (char *)dec.sig.text + dec.sig.length;
    while (dec.sig.length > 1 && *--p == '0') {
        --dec.sig.length;
        ++dec.exp;
    }

    switch (*dec.sig.text) {
    case '0':
        dec.exp = 0;
        break;

    case 'I':
        if (num < 0) {
            p = buff - 5;
            if (isupper(format.conversion_char))
                copy_literal5(p, "-INF");
            else
                copy_literal5(p, "-inf");
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char))
                copy_literal4(p, "INF");
            else
                copy_literal4(p, "inf");
        }
        return p;

    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (isupper(format.conversion_char))
                copy_literal5(p, "-NAN");
            else
                copy_literal5(p, "-nan");
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char))
                copy_literal4(p, "NAN");
            else
                copy_literal4(p, "nan");
        }
        return p;
    }

    dec.exp += dec.sig.length - 1;
    p = buff;
    *--p = 0;

    switch (format.conversion_char) {
    case 'g':
    case 'G':
        if (dec.sig.length > format.precision)
            round_decimal(&dec, format.precision);

        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form)
                --format.precision;
            else
                format.precision = dec.sig.length - 1;

            if (format.conversion_char == 'g')
                format.conversion_char = 'e';
            else
                format.conversion_char = 'E';

            goto e_format;
        }

        if (format.alternate_form)
            format.precision -= dec.exp + 1;
        else if ((format.precision = dec.sig.length - (dec.exp + 1)) < 0)
            format.precision = 0;

        goto f_format;

    case 'e':
    case 'E':
    e_format:
        if (dec.sig.length > format.precision + 1)
            round_decimal(&dec, format.precision + 1);

        n = dec.exp;
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }

        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }

        *--p = sign;
        *--p = format.conversion_char;

        if (buff - p + format.precision > max_width)
            return 0;

        if (dec.sig.length < format.precision + 1) {
            for (n = format.precision + 2 - dec.sig.length; --n;)
                *--p = '0';
        }

        q = (char *)dec.sig.text + dec.sig.length;
        for (n = dec.sig.length; --n;)
            *--p = *--q;

        if (format.precision || format.alternate_form)
            *--p = '.';

        *--p = *dec.sig.text;

        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';

        break;

    case 'f':
    case 'F':
    f_format:
        if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
            frac_digits = 0;

        if (frac_digits > format.precision) {
            round_decimal(&dec, dec.sig.length - (frac_digits - format.precision));
            if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
                frac_digits = 0;
        }

        if ((int_digits = dec.exp + 1) < 0)
            int_digits = 0;

        if (int_digits + frac_digits > max_width)
            return 0;

        q = (char *)dec.sig.text + dec.sig.length;

        for (digits = 0; digits < (format.precision - frac_digits); ++digits)
            *--p = '0';

        for (digits = 0; digits < frac_digits && digits < dec.sig.length; ++digits)
            *--p = *--q;

        for (; digits < frac_digits; ++digits)
            *--p = '0';

        if (format.precision || format.alternate_form)
            *--p = '.';

        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.sig.length; ++digits)
                *--p = '0';
            for (; digits < int_digits; ++digits)
                *--p = *--q;
        } else {
            *--p = '0';
        }

        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';

        break;
    }

    return p;
}
