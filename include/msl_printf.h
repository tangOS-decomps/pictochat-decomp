#ifndef MSL_PRINTF_H
#define MSL_PRINTF_H

// MSL printf internals: one parsed %-conversion.

typedef char *va_list;

/* MSL's va_start on this target: the first variadic argument sits in the next
   word after the last named one. */
#define va_start(ap, last) ((ap) = (va_list)(((int)&(last) & ~3) + 4))

int FUN_02334528(char *s, unsigned int n, const char *format, va_list arg);   /* vsnprintf */
int FUN_02334564(char *s, const char *format, ...);                         /* sprintf */

typedef struct print_format {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

enum justification_options { left_justification, right_justification, zero_fill };
enum sign_options { only_minus, sign_always, space_holder };
enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    wchar_argument,
    intmax_argument,
    size_t_argument,
    ptrdiff_argument,
    long_double_argument
};

#define bad_conversion 0xff
#define max_width 509

char *long2str(long num, char *buff_ptr, print_format format);

#endif // MSL_PRINTF_H
