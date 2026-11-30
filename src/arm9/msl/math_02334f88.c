// flags: -O4,p

#define __HI(x) *(1 + (int *)&x)

// Nonzero when the sign bit of x is set.
int __signbitd(double x)
{
    return __HI(x) & 0x80000000;
}

#define __LO(x) *(int *)&x

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

int __fpclassifyd(double x)
{
    switch (__HI(x) & 0x7ff00000) {
    case 0x7ff00000:
        if ((__HI(x) & 0x000fffff) || __LO(x))
            return FP_NAN;
        else
            return FP_INFINITE;
    case 0:
        if ((__HI(x) & 0x000fffff) || __LO(x))
            return FP_SUBNORMAL;
        else
            return FP_ZERO;
    }
    return FP_NORMAL;
}
