#include "include/msl_printf.h"

typedef unsigned int size_t;
typedef unsigned short wchar_t;

typedef void *(*__OutputProc)(void *arg, const char *s, size_t n);

#define MAX_BUFF 512

char *FUN_023345d0(const char *s, int c);   // strchr
size_t strlen(const char *s);
void *memchr(const void *s, int c, size_t n);
size_t wcstombs(char *s, const wchar_t *pwcs, size_t n);
const char *parse_format(const char *format_string, va_list *arg, print_format *format);
char *long2str(long num, char *buff_ptr, print_format format);
char *longlong2str(long long num, char *buff_ptr, print_format format);
char *float2str(double num, char *buff, print_format format);
char *double2hex(double num, char *buff, print_format format);

#define va_arg(ap, T) (*(T *)((ap += sizeof(T)) - sizeof(T)))

static const wchar_t empty_wstring[1] = { 0 };

// Without this the compiler flips the "goto invalid_conversion" branches in
// the integer cases into skip-over-jump pairs; the library was built with it off.
#pragma opt_optimizecontrolflow off

// MSL printf engine: walks the format string, writes literal runs through
// WriteProc, and formats each conversion into a local buffer.
// Returns the number of characters written, or -1 if WriteProc fails.
// decomp: module=unk_autoload_0 addr=0x02333f20 name=__pformatter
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
