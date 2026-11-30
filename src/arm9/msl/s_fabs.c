// flags: -O4,p

// High word of a double (little-endian ARM: sign and exponent).
#define __HI(x) *(1 + (int *)&x)

double fabs(double x)
{
    __HI(x) &= 0x7fffffff;
    return x;
}
