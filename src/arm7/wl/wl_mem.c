// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/os_wram_arm7.h"

// Copies `size` bytes rounded up to whole halfwords (MIi_CpuCopy16).
void WlMem_Copy16(void *dst, const void *src, u32 size)
{
    FUN_037fea3c(src, dst, (size + 1) & ~1);
}

// Splits a packed 0x24-byte header + trailing payload out of `src`: the header
// is copied to `hdr`, and when `len` is non-zero the payload following it is
// copied to `body` rounded up to a halfword count.

void WlRx_CopyFrame(const unsigned char *src, void *hdr, void *body, int len)
{
    FUN_037cb78c(hdr, src, 0x24);
    if (len != 0) {
        FUN_037cb78c(body, src + 0x24, (len + 1) & ~1);
    }
}

// Same shape as WlRx_CopyFrame but the payload starts at +0x28 instead of +0x24:
// copies the 0x24-byte header to `hdr`, then the halfword-rounded payload to
// `body` when `len` is non-zero.

void WlRx_CopyWepFrame(const unsigned char *src, void *hdr, void *body, int len)
{
    FUN_037cb78c(hdr, src, 0x24);
    if (len != 0) {
        FUN_037cb78c(body, src + 0x28, (len + 1) & ~1);
    }
}

void WlMem_WriteByte(unsigned short *dst, unsigned short value)
{
    if ((unsigned int)dst & 1) {
        *(unsigned short *)((char *)dst - 1) =
            (*(unsigned short *)((char *)dst - 1) & 0xff) | (value << 8);
    } else {
        *dst = (*dst & 0xff00) | (value & 0xff);
    }
}

// Reads one byte from WL MAC memory, which only takes halfword reads: an odd
// address reads the halfword below it and keeps the high byte.
u32 WlMem_ReadByte(const void *addr)
{
    u8 value;
    if ((u32)addr & 1) {
        value = *(const u16 *)((u32)addr - 1) >> 8;
    } else {
        value = *(const u16 *)addr;
    }
    return value & 0xff;
}

#pragma push
// Programs the adjacent halfwords at +0x5f0/+0x5f2 of the ARM7 state block:
// the first gets the 8-byte-aligned payload length plus the 5-byte header, the
// second the caller's control word with its enable bit forced on.
//
// The two halfwords are adjacent but are reached through two different objects
// (a descriptor at +0x500 whose field sits at +0xf0, and a control block at
// +0x5f0 whose field sits at +2), so the ROM materialises a fresh
// `base + 0x5f0` for the second store rather than reusing the `base + 0x500`
// register from the first.  mwcc's copy/address propagation rewrites that
// second address back onto the first register - `#pragma opt_propagation off`
// is what keeps the two base computations apart.  (Phrasing alone does not do
// it: inline casts, a named local, an `unsigned short` array index, a
// `volatile` qualifier, a static inline helper taking the pointer by value, a
// second deref of 0x0380fff4, `#pragma opt_common_subs off` and -O4,p/-O2 were
// all tried and all still fold to `strh [r0, #0xf2]`.)
#pragma opt_propagation off

typedef struct Len8d88 {
    char pad[0xf0];
    unsigned short f0;
} Len8d88;

typedef struct Ctl8d88 {
    char pad[2];
    unsigned short f2;
} Ctl8d88;

void FUN_022d8d88(unsigned int len, unsigned int ctl)
{
    char *base = *(char **)0x0380fff4;
    Ctl8d88 *c = (Ctl8d88 *)(base + 0x5f0);

    ((Len8d88 *)(base + 0x500))->f0 = (unsigned short)((len & 0xfff8) + 5);
    c->f2 = (unsigned short)(ctl | 1);
}
#pragma pop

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

// Steps the 16-bit linear congruential generator at +0x5f0 of the ARM7 state
// block (seed = seed * mul + add) and returns the new seed.

unsigned short WlRand_Next(void)
{
    WlRand *r = &(*(WlRandWork **)0x0380fff4)->rand;

    r->seed = r->seed * r->mul + r->add;
    return r->seed;
}

// Folds one byte of data into a 16-bit CRC, a nibble at a time, using the
// 16-entry half-word table at 0x023163f8.  The table is XOR-linear, so the
// usual tbl[(crc ^ data) & 0xf] step is written out as the two separate
// lookups tbl[crc & 0xf] ^ tbl[data & 0xf].

extern const unsigned short G_023163f8[];

unsigned short WlMem_UpdateCrc16(int data, int crc)
{
    unsigned short hi;
    unsigned short c;

    hi = (crc >> 4) & 0xfff;
    c = (G_023163f8[crc & 0xf] ^ hi) ^ G_023163f8[data & 0xf];
    hi = (c >> 4) & 0xfff;
    return (G_023163f8[c & 0xf] ^ hi) ^ G_023163f8[(data >> 4) & 0xf];
}

//
// Stamps the magic pair 0xb6b8 / 0x1d46 into the two halfwords immediately
// below the context's buffer, and mirrors it into the buffer's own 0xc/0xe
// slots. If the magic is already present nothing happens and 0 is returned;
// otherwise a global counter at +0x3fa of the block pointed at by 0x0380fff4
// is bumped and 1 is returned.

typedef struct Buf {
    unsigned short f00;
    unsigned short f02;
    unsigned short f04;
    unsigned short f06;
    unsigned short f08;
    unsigned short f0a;
    unsigned short f0c;
    unsigned short f0e;
} Buf;

typedef struct Ctx {
    char pad[8];
    Buf *buf;
} Ctx;

typedef struct Stats {
    char pad[0x3fa];
    unsigned short count;
} Stats;

int WlMem_MarkBuffer(Ctx *s)
{
    unsigned short *p;
    Buf *b = s->buf;

    p = (unsigned short *)b - 2;
    if (p[0] == 0xb6b8 && p[1] == 0x1d46)
        return 0;

    b->f0a = 1;
    p[0] = 0xb6b8;
    p[1] = 0x1d46;
    b = s->buf;
    b->f0c = 0xb6b8;
    b->f0e = 0x1d46;
    (*(Stats **)0x0380fff4)->count++;
    return 1;
}
