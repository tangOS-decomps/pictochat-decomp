// decomp: module=unk_autoload_0 addr=0x02334704 name=frexp
#define __HI(x) *(1 + (int *)&x)
#define __LO(x) *(int *)&x

static const double two54 = 1.80143985094819840000e+16;     // 0x43500000 00000000

// fdlibm frexp: splits x into a mantissa in [0.5, 1) and a power of two.
double frexp(double x, int *eptr)
{
    int hx, ix, lx;

    hx = __HI(x);
    ix = 0x7fffffff & hx;
    lx = __LO(x);
    *eptr = 0;
    if (ix >= 0x7ff00000 || ((ix | lx) == 0))
        return x;       // 0, inf, nan
    if (ix < 0x00100000) {      // subnormal
        x *= two54;
        hx = __HI(x);
        ix = hx & 0x7fffffff;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    __HI(x) = hx;
    return x;
}
