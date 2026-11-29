// decomp: module=unk_autoload_0 addr=0x023346cc name=copysign
// High word of a double (little-endian ARM: sign and exponent).
#define __HI(x) *(1 + (int *)&x)

double copysign(double x, double y)
{
    __HI(x) = (__HI(x) & 0x7fffffff) | (__HI(y) & 0x80000000);
    return x;
}
