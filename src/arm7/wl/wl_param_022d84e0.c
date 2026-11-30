// flags: -O4,s -noThumb

// Returns the requested bit of the 16-bit flag word at +0x32c of the structure
// pointed to by 0x0380fff4 - masked in place, not shifted down, so the result is
// the bit's own value rather than 0/1.

unsigned int WlParam_IsChannelEnabled(unsigned int bit)
{
    return *(unsigned short *)(*(int *)0x0380fff4 + 0x32c) & (1 << bit);
}

// Folds a HID-style key report into the two 16-bit bitmasks at *out.  Byte +1
// of the report is the item count, bytes +2.. are the items; the low 7 bits of
// each item index the usage table at 0x023164ec (1-based, 0x78 entries) and
// bit 7 says whether the item is pressed.  Anything out of range, or mapped to
// 0xff, collapses onto bit 15.  out[1] always accumulates, out[0] only for
// pressed items.
// NOTE: verify with --size 0xb4, not funcs.json's 0xb0 - the stated size
// excludes this function's own trailing pool word.

extern unsigned int WlMem_ReadByte(unsigned char *addr);

extern unsigned short G_023164ec[];

void WlIe_ParseRates(unsigned char *report, unsigned short *out)
{
    unsigned char *items;
    unsigned int i;
    unsigned int n;

    out[0] = 0;
    out[1] = 0;

    n = WlMem_ReadByte(report + 1);
    items = report + 2;

    for (i = 0; i < n; i++) {
        unsigned int item = WlMem_ReadByte(items + i);
        unsigned int idx = (item & 0x7f) - 1;
        unsigned int bit;

        if (idx < 0x78 && (bit = G_023164ec[idx]) != 0xff) {
            out[1] |= 1 << bit;
            if (item & 0x80) {
                out[0] |= 1 << bit;
            }
        } else {
            out[1] |= 0x8000;
            if (item & 0x80) {
                out[0] |= 0x8000;
            }
        }
    }
}

//
// Reads the mode halfword at +0x330 of the object hanging off the global at
// 0x0380fff4 and turns it into a timing value: mode 0 yields 10 only when bit
// 0 of the flags halfword at +0x3a4 is set, mode 1 always yields 10, and
// anything else (including mode 0 with the bit clear) yields 20.
//
// The two field offsets are past what a ldrh displacement can reach, so the
// object is described from its own base and mwcc hoists the shared
// `add rN,rN,#0x300` itself - writing the +0x300 as an explicit pointer local
// instead inverts the colouring of the base and the mode temp.

typedef struct Ctx {
    char pad000[0x330];
    unsigned short mode;
    char pad332[0x72];
    unsigned short flags;
} Ctx;

extern Ctx *G_0380fff4;

int WlParam_GetRateCost(void)
{
    switch (G_0380fff4->mode) {
    case 0:
        if (G_0380fff4->flags & 1)
            return 10;
        break;
    case 1:
        return 10;
    }
    return 20;
}
