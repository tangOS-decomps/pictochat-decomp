// decomp: module=arm7 addr=0x022d8dd4 name=WlRand_Next
// flags: -O4,s -noThumb

// Steps the 16-bit linear congruential generator at +0x5f0 of the ARM7 state
// block (seed = seed * mul + add) and returns the new seed.

typedef struct WlRand {
    unsigned short mul;         /* +0x5f0 */
    unsigned short add;         /* +0x5f2 */
    unsigned short seed;        /* +0x5f4 */
} WlRand;

typedef struct WlRandWork {
    unsigned char pad[0x5f0];
    WlRand rand;                /* +0x5f0 */
} WlRandWork;

unsigned short WlRand_Next(void)
{
    WlRand *r = &(*(WlRandWork **)0x0380fff4)->rand;

    r->seed = r->seed * r->mul + r->add;
    return r->seed;
}
