#include "include/msl_printf.h"
#include "include/msl_decimal.h"

// The library's strcpy of a short literal compiles to an inlined
// byte-wise block copy of the whole literal, terminator included.
typedef struct { char text[4]; } Literal4;
typedef struct { char text[5]; } Literal5;
typedef struct { char text[6]; } Literal6;

static inline void copy_literal4(char *dst, const char *src) { *(Literal4 *)dst = *(const Literal4 *)src; }
static inline void copy_literal5(char *dst, const char *src) { *(Literal5 *)dst = *(const Literal5 *)src; }
static inline void copy_literal6(char *dst, const char *src) { *(Literal6 *)dst = *(const Literal6 *)src; }

double fabs(double x);
void __num2dec(const decform *f, double x, decimal *d);
char *long2str(long num, char *buff_ptr, print_format format);

// The byte swap below keeps its plain index form only with this off.
#pragma opt_strength_reduction off

// MSL printf: formats a double for %a/%A as 0x1.hhhp+d, written backwards
// from buff. Returns the first character, or NULL if the precision is too big.
// decomp: module=unk_autoload_0 addr=0x02333648 name=double2hex
char *double2hex(double num, char *buff, print_format format)
{
    char *p;
    unsigned char *q;
    unsigned char working_byte;
    int expbits, expmask;
    unsigned snum;
    long exp;
    print_format exp_format;
    int hex_precision;
    int mantissa_bit;
    decform form;
    decimal dec;
    int i;
    double ld;

    ld = num;
    if (format.precision > max_width)
        return 0;

    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, ld, &dec);

    if (fabs(num) == 0.0) {
        p = buff - 6;
        copy_literal6(p, "0x0p0");
        return p;
    }

    if (dec.sig.text[0] == 'I') {
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                copy_literal5(p, "-INF");
            else
                copy_literal5(p, "-inf");
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                copy_literal4(p, "INF");
            else
                copy_literal4(p, "inf");
        }
        return p;
    } else if (dec.sig.text[0] == 'N') {
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                copy_literal5(p, "-NAN");
            else
                copy_literal5(p, "-nan");
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                copy_literal4(p, "NAN");
            else
                copy_literal4(p, "nan");
        }
        return p;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options = sign_always;
    exp_format.precision_specified = 0;
    exp_format.alternate_form = 0;
    exp_format.argument_options = normal_argument;
    exp_format.field_width = 0;
    exp_format.precision = 1;
    exp_format.conversion_char = 'd';

    // Put the double in big-endian byte order.
    for (i = 0; i < 4; i++) {
        char tmp = ((char *)&num)[i];
        ((char *)&num)[i] = ((char *)&num)[7 - i];
        ((char *)&num)[7 - i] = tmp;
    }

    expbits = 11;
    expmask = 0x7ff;

    snum = ((unsigned char *)&num)[0] << 25;
    snum |= ((unsigned char *)&num)[1] << 17;
    snum = (snum >> (32 - expbits)) & expmask;
    exp = snum - (expmask >> 1);

    p = long2str(exp, buff, exp_format);
    if (format.conversion_char == 'a')
        *--p = 'p';
    else
        *--p = 'P';

    q = (unsigned char *)&num;
    mantissa_bit = (1 + expbits + format.precision * 4) - 1;

    for (hex_precision = format.precision; hex_precision >= 1; hex_precision--) {
        if (mantissa_bit < 64) {
            int mantissa_byte = mantissa_bit >> 3;

            working_byte = q[mantissa_byte] >> (7 - (mantissa_bit & 7));
            if ((mantissa_bit & ~7) != ((mantissa_bit - 4) & ~7))
                working_byte |= (q[mantissa_byte - 1] << 8) >> (7 - (mantissa_bit & 7));

            if ((working_byte &= 0x0f) < 10)
                working_byte += '0';
            else if (format.conversion_char == 'a')
                working_byte += 'a' - 10;
            else
                working_byte += 'A' - 10;
        } else {
            working_byte = '0';
        }
        *--p = working_byte;
        mantissa_bit -= 4;
    }

    if (format.precision || format.alternate_form)
        *--p = '.';
    *--p = '1';

    if (format.conversion_char == 'a')
        *--p = 'x';
    else
        *--p = 'X';
    *--p = '0';

    if (dec.sign)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}
