// decomp: module=unk_autoload_0 addr=0x023346ec name=fabs
// High word of a double (little-endian ARM: sign and exponent).
#define __HI(x) *(1 + (int *)&x)

double fabs(double x)
{
    __HI(x) &= 0x7fffffff;
    return x;
}
