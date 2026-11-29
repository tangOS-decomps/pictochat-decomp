// decomp: module=unk_autoload_0 addr=0x02334f88 name=__signbitd
#define __HI(x) *(1 + (int *)&x)

// Nonzero when the sign bit of x is set.
int __signbitd(double x)
{
    return __HI(x) & 0x80000000;
}
