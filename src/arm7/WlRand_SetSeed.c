// decomp: module=arm7 addr=0x022d8dbc name=WlRand_SetSeed
// flags: -O4,s -noThumb

// Seeds the pseudo-random generator kept at +0x5f0 of the ARM7 state block
// (see WlRand_Next).

typedef struct WlRand {
    unsigned short mul;         /* +0x5f0 */
    unsigned short add;         /* +0x5f2 */
    unsigned short seed;        /* +0x5f4 */
} WlRand;

typedef struct WlRandWork {
    unsigned char pad[0x5f0];
    WlRand rand;                /* +0x5f0 */
} WlRandWork;

void WlRand_SetSeed(unsigned short seed)
{
    (*(WlRandWork **)0x0380fff4)->rand.seed = seed;
}
