#ifndef MSL_DECIMAL_H
#define MSL_DECIMAL_H

// MSL's decimal form of a floating-point value, used by printf and the
// string-to-number conversions.

#define SIGDIGLEN 36

typedef struct decimal {
    char sign;
    char unk_01;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[SIGDIGLEN];
        unsigned char unused;
    } sig;
} decimal;

#endif // MSL_DECIMAL_H
