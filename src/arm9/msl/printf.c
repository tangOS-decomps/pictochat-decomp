// flags: -O4,p
#include "include/msl_printf.h"
#include "include/msl_decimal.h"
#include "include/msl_string.h"

// MSL printf: parses one %-conversion into a print_format.
// Matches on mwccarm 2.0/sp2p2 and later only; older builds place the
// mid-function literal pool one block later.

extern const unsigned short G_0233a154[];   // __ctype_map
#define isdigit(c) (((c) < 0 || (c) >= 0x80) ? 0 : (G_0233a154[c] & 8))

#define va_arg_int(ap) (*(int *)((ap += 4) - 4))

const char *parse_format(const char *format_string, va_list *arg, print_format *format)
{
    print_format f;
    const char *s = format_string;
    int c;
    int flag_found;

    f.justification_options = right_justification;
    f.sign_options = only_minus;
    f.precision_specified = 0;
    f.alternate_form = 0;
    f.argument_options = normal_argument;
    f.field_width = 0;
    f.precision = 0;

    if ((c = *++s) == '%') {
        f.conversion_char = c;
        *format = f;
        return s + 1;
    }

    for (;;) {
        flag_found = 1;
        switch (c) {
        case '-':
            f.justification_options = left_justification;
            break;
        case '+':
            f.sign_options = sign_always;
            break;
        case ' ':
            if (f.sign_options != sign_always)
                f.sign_options = space_holder;
            break;
        case '#':
            f.alternate_form = 1;
            break;
        case '0':
            if (f.justification_options != left_justification)
                f.justification_options = zero_fill;
            break;
        default:
            flag_found = 0;
            break;
        }
        if (flag_found)
            c = *++s;
        else
            break;
    }

    if (c == '*') {
        if ((f.field_width = va_arg_int(*arg)) < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }
        c = *++s;
    } else {
        while (isdigit(c)) {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        }
    }

    if (f.field_width > max_width) {
        f.conversion_char = bad_conversion;
        *format = f;
        return s + 1;
    }

    if (c == '.') {
        f.precision_specified = 1;
        if ((c = *++s) == '*') {
            if ((f.precision = va_arg_int(*arg)) < 0)
                f.precision_specified = 0;
            c = *++s;
        } else {
            while (isdigit(c)) {
                f.precision = (f.precision * 10) + (c - '0');
                c = *++s;
            }
        }
    }

    flag_found = 1;
    switch (c) {
    case 'h':
        f.argument_options = short_argument;
        if (s[1] == 'h') {
            f.argument_options = char_argument;
            c = *++s;
        }
        break;
    case 'l':
        f.argument_options = long_argument;
        if (s[1] == 'l') {
            f.argument_options = long_long_argument;
            c = *++s;
        }
        break;
    case 'L':
        f.argument_options = long_double_argument;
        break;
    case 'j':
        f.argument_options = intmax_argument;
        break;
    case 't':
        f.argument_options = ptrdiff_argument;
        break;
    case 'z':
        f.argument_options = size_t_argument;
        break;
    default:
        flag_found = 0;
        break;
    }
    if (flag_found)
        c = *++s;

    f.conversion_char = c;

    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (f.argument_options == long_double_argument) {
            f.conversion_char = bad_conversion;
            break;
        }
        if (!f.precision_specified)
            f.precision = 1;
        else if (f.justification_options == zero_fill)
            f.justification_options = right_justification;
        break;

    case 'f':
    case 'F':
        if (f.argument_options == short_argument || f.argument_options == intmax_argument
            || f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument
            || f.argument_options == long_long_argument) {
            f.conversion_char = bad_conversion;
            break;
        }
        if (!f.precision_specified)
            f.precision = 6;
        break;

    case 'a':
    case 'A':
        if (!f.precision_specified)
            f.precision = 13;
        if (f.argument_options == short_argument || f.argument_options == intmax_argument
            || f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument
            || f.argument_options == long_long_argument || f.argument_options == char_argument)
            f.conversion_char = bad_conversion;
        break;

    case 'g':
    case 'G':
        if (!f.precision)
            f.precision = 1;
    case 'e':
    case 'E':
        if (f.argument_options == short_argument || f.argument_options == intmax_argument
            || f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument
            || f.argument_options == long_long_argument || f.argument_options == char_argument) {
            f.conversion_char = bad_conversion;
            break;
        }
        if (!f.precision_specified)
            f.precision = 6;
        break;

    case 'p':
        f.conversion_char = 'x';
        f.alternate_form = 1;
        f.argument_options = long_argument;
        f.precision = 8;
        break;

    case 'c':
        if (f.argument_options == long_argument)
            f.argument_options = wchar_argument;
        else if (f.precision_specified || f.argument_options != normal_argument)
            f.conversion_char = bad_conversion;
        break;

    case 's':
        if (f.argument_options == long_argument)
            f.argument_options = wchar_argument;
        else if (f.argument_options != normal_argument)
            f.conversion_char = bad_conversion;
        break;

    case 'n':
        if (f.argument_options == long_double_argument)
            f.conversion_char = bad_conversion;
        break;

    default:
        f.conversion_char = bad_conversion;
        break;
    }

    *format = f;
    return s + 1;
}

// MSL printf: formats a long backwards from buff_ptr for %d %i %o %u %x %X.
// Returns the first character, or NULL if it would not fit.
char *long2str(long num, char *buff_ptr, print_format format)
{
    unsigned long unsigned_num, base;
    char *p;
    int n, digits;
    int minus_sign;

    unsigned_num = num;
    minus_sign = 0;
    p = buff_ptr;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != 0x80000000)
                unsigned_num = -num;
            minus_sign = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10)
            n += '0';
        else if (format.conversion_char == 'x')
            n += 'a' - 10;
        else
            n += 'A' - 10;
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus_sign || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if (buff_ptr - p + format.precision > max_width)
        return 0;

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus_sign)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}

// MSL printf: long2str for long long arguments (%lld and friends).
char *longlong2str(long long num, char *buff_ptr, print_format format)
{
    unsigned long long unsigned_num, base;
    char *p;
    int n, digits;
    int minus_sign;

    unsigned_num = num;
    minus_sign = 0;
    p = buff_ptr;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o'))
        return p;

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != 0x8000000000000000LL)
                unsigned_num = -num;
            minus_sign = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10)
            n += '0';
        else if (format.conversion_char == 'x')
            n += 'a' - 10;
        else
            n += 'A' - 10;
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus_sign || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if (buff_ptr - p + format.precision > max_width)
        return 0;

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus_sign)
        *--p = '-';
    else if (format.sign_options == sign_always)
        *--p = '+';
    else if (format.sign_options == space_holder)
        *--p = ' ';

    return p;
}

#pragma push
// The library's strcpy of a short literal compiles to an inlined
// byte-wise block copy of the whole literal, terminator included.
typedef struct { char text[4]; } Literal4;
typedef struct { char text[5]; } Literal5;
typedef struct { char text[6]; } Literal6;

static inline void copy_literal4(char *dst, const char *src) { *(Literal4 *)dst = *(const Literal4 *)src; }
static inline void copy_literal5(char *dst, const char *src) { *(Literal5 *)dst = *(const Literal5 *)src; }
static inline void copy_literal6(char *dst, const char *src) { *(Literal6 *)dst = *(const Literal6 *)src; }

double fabs(double x);

// The byte swap below keeps its plain index form only with this off.
#pragma opt_strength_reduction off

// MSL printf: formats a double for %a/%A as 0x1.hhhp+d, written backwards
// from buff. Returns the first character, or NULL if the precision is too big.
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
#pragma pop

// MSL printf: rounds a decimal's digit string to new_length digits
// (round half to even), carrying into the exponent when needed.
void round_decimal(decimal *dec, int new_length)
{
    char c;
    char *p;
    int carry;

    if (new_length < 0) {
return_zero:
        dec->exp = 0;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }

    if (new_length >= dec->sig.length)
        return;

    p = (char *)dec->sig.text + new_length + 1;
    c = *--p - '0';

    if (c == 5) {
        char *q = &((char *)dec->sig.text)[dec->sig.length];

        while (--q > p && *q == '0')
            ;
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }

    while (new_length != 0) {
        c = *--p - '0' + carry;
        if ((carry = (c > 9)) != 0 || c == 0) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }

    if (carry != 0) {
        dec->exp += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == 0) {
        goto return_zero;
    }

    dec->sig.length = new_length;
}

// The library's strcpy of a short literal compiles to an inlined
// byte-wise block copy of the whole literal, terminator included.

static inline int isupper(int c) { return (c < 0 || c >= 0x80) ? 0 : (G_0233a154[c] & 0x200); }

// MSL printf: formats a double for %e %E %f %F %g %G, written backwards
// from buff. Returns the first character, or NULL if it would not fit.
// Matches on mwccarm 2.0/sp2p2 and later only.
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

#pragma push
typedef void *(*__OutputProc)(void *arg, const char *s, size_t n);

#define MAX_BUFF 512

#define va_arg(ap, T) (*(T *)((ap += sizeof(T)) - sizeof(T)))

static const wchar_t empty_wstring[1] = { 0 };

// Without this the compiler flips the "goto invalid_conversion" branches in
// the integer cases into skip-over-jump pairs; the library was built with it off.
#pragma opt_optimizecontrolflow off

// MSL printf engine: walks the format string, writes literal runs through
// WriteProc, and formats each conversion into a local buffer.
// Returns the number of characters written, or -1 if WriteProc fails.
int __pformatter(__OutputProc WriteProc, void *WriteProcArg, const char *format_str, va_list arg)
{
    int num_chars, chars_written;
    print_format format;
    long long_num;
    long long long_long_num;
    long double long_double_num;
    const char *curr_format;
    char buff[MAX_BUFF];
    char *buff_ptr;
    int n;
    char fill_char = ' ';
    char blank;

    num_chars = 0;

    while (*format_str) {
        curr_format = FUN_023345d0(format_str, '%');

        if (!curr_format) {
            num_chars += (n = strlen(format_str));
            if (n && !(*WriteProc)(WriteProcArg, format_str, n))
                return -1;
            break;
        }

        num_chars += (n = curr_format - format_str);
        if (n && !(*WriteProc)(WriteProcArg, format_str, n))
            return -1;

        format_str = parse_format(curr_format, &arg, &format);

        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == long_argument)
                long_num = va_arg(arg, long);
            else if (format.argument_options == long_long_argument)
                long_long_num = va_arg(arg, long long);
            else if (format.argument_options == intmax_argument)
                long_long_num = va_arg(arg, long long);
            else if (format.argument_options == size_t_argument)
                long_num = va_arg(arg, long);
            else if (format.argument_options == ptrdiff_argument)
                long_num = va_arg(arg, long);
            else
                long_num = va_arg(arg, int);

            if (format.argument_options == short_argument)
                long_num = (short)long_num;
            if (format.argument_options == char_argument)
                long_num = (signed char)long_num;

            if (format.argument_options == long_long_argument || format.argument_options == intmax_argument) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + MAX_BUFF, format)))
                    goto invalid_conversion;
            } else {
                if (!(buff_ptr = long2str(long_num, buff + MAX_BUFF, format)))
                    goto invalid_conversion;
            }
            n = buff + MAX_BUFF - 1 - buff_ptr;
            break;

        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == long_argument)
                long_num = va_arg(arg, unsigned long);
            else if (format.argument_options == long_long_argument)
                long_long_num = va_arg(arg, long long);
            else if (format.argument_options == intmax_argument)
                long_long_num = va_arg(arg, long long);
            else if (format.argument_options == size_t_argument)
                long_num = va_arg(arg, size_t);
            else if (format.argument_options == ptrdiff_argument)
                long_num = va_arg(arg, long);
            else
                long_num = va_arg(arg, unsigned int);

            if (format.argument_options == short_argument)
                long_num = (unsigned short)long_num;
            if (format.argument_options == char_argument)
                long_num = (unsigned char)long_num;

            if (format.argument_options == long_long_argument || format.argument_options == intmax_argument) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + MAX_BUFF, format)))
                    goto invalid_conversion;
            } else {
                if (!(buff_ptr = long2str(long_num, buff + MAX_BUFF, format)))
                    goto invalid_conversion;
            }
            n = buff + MAX_BUFF - 1 - buff_ptr;
            break;

        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument_options == long_double_argument)
                long_double_num = va_arg(arg, long double);
            else
                long_double_num = va_arg(arg, double);

            if (!(buff_ptr = float2str(long_double_num, buff + MAX_BUFF, format)))
                goto invalid_conversion;
            n = buff + MAX_BUFF - 1 - buff_ptr;
            break;

        case 'a':
        case 'A':
            if (format.argument_options == long_double_argument)
                long_double_num = va_arg(arg, long double);
            else
                long_double_num = va_arg(arg, double);

            if (!(buff_ptr = double2hex(long_double_num, buff + MAX_BUFF, format)))
                goto invalid_conversion;
            n = buff + MAX_BUFF - 1 - buff_ptr;
            break;

        case 's':
            if (format.argument_options == wchar_argument) {
                const wchar_t *wcs_ptr = va_arg(arg, wchar_t *);
                if (wcs_ptr == 0)
                    wcs_ptr = empty_wstring;
                if ((int)wcstombs(buff, wcs_ptr, MAX_BUFF) < 0)
                    goto invalid_conversion;
                buff_ptr = buff;
            } else {
                buff_ptr = va_arg(arg, char *);
            }

            if (buff_ptr == 0)
                buff_ptr = "";

            if (format.alternate_form) {
                n = *(unsigned char *)buff_ptr++;
                if (format.precision_specified && n > format.precision)
                    n = format.precision;
            } else if (format.precision_specified) {
                char *s;
                n = format.precision;
                if ((s = memchr(buff_ptr, 0, n)) != 0)
                    n = s - buff_ptr;
            } else {
                n = strlen(buff_ptr);
            }
            break;

        case 'n':
            buff_ptr = va_arg(arg, char *);
            switch (format.argument_options) {
            case normal_argument:
                *(int *)buff_ptr = num_chars;
                break;
            case short_argument:
                *(short *)buff_ptr = num_chars;
                break;
            case long_argument:
                *(long *)buff_ptr = num_chars;
                break;
            case intmax_argument:
                *(long long *)buff_ptr = num_chars;
                break;
            case size_t_argument:
                *(size_t *)buff_ptr = num_chars;
                break;
            case ptrdiff_argument:
                *(long *)buff_ptr = num_chars;
                break;
            case long_long_argument:
                *(long long *)buff_ptr = num_chars;
                break;
            }
            continue;

        case 'c':
            buff_ptr = buff;
            *buff_ptr = va_arg(arg, int);
            n = 1;
            break;

        case '%':
            buff_ptr = buff;
            *buff_ptr = '%';
            n = 1;
            break;

        case bad_conversion:
        default:
        invalid_conversion:
            n = strlen(curr_format);
            if (n && !(*WriteProc)(WriteProcArg, curr_format, n))
                return -1;
            return num_chars + n;
        }

        chars_written = n;

        if (format.justification_options != left_justification) {
            fill_char = (format.justification_options == zero_fill) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-' || *buff_ptr == ' ') && fill_char == '0') {
                if ((*WriteProc)(WriteProcArg, buff_ptr, 1) == 0)
                    return -1;
                ++buff_ptr;
                n--;
            }
            while (chars_written < format.field_width) {
                if ((*WriteProc)(WriteProcArg, &fill_char, 1) == 0)
                    return -1;
                ++chars_written;
            }
        }

        if (n && !(*WriteProc)(WriteProcArg, buff_ptr, n))
            return -1;

        if (format.justification_options == left_justification) {
            while (chars_written < format.field_width) {
                blank = ' ';
                if ((*WriteProc)(WriteProcArg, &blank, 1) == 0)
                    return -1;
                ++chars_written;
            }
        }

        num_chars += chars_written;
    }

    return num_chars;
}
#pragma pop
