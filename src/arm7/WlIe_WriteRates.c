// decomp: module=arm7 addr=0x022e00ec name=WlIe_WriteRates
// flags: -O4,s -noThumb
//
// Writes the supported-rates element (id 1) of the current BSS to dst: one
// byte per supported rate from G_023165FC, with 0x80 set on basic rates.
// Returns the bytes written.

typedef struct WlBssInfo {
    unsigned char pad0[0x1e];
    unsigned short ssidLength;      /* +0x1e */
    unsigned char ssid[0x40];       /* +0x20 */
    unsigned short basicRates;      /* +0x60 */
    unsigned short supportedRates;  /* +0x62 */
} WlBssInfo;

typedef struct WlWork {
    unsigned char pad0[0x344];
    WlBssInfo bss;                  /* +0x344 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void FUN_022d8d40(unsigned char *addr, unsigned int value);
extern unsigned int FUN_022d8d6c(const unsigned char *addr);

extern const unsigned short G_023165FC[16];

unsigned int WlIe_WriteRates(unsigned char *dst)
{
    WlBssInfo *bss = &WL_WORK->bss;
    unsigned int pos = 0;
    unsigned int i;

    FUN_022d8d40(dst, 1);
    pos += 2;
    for (i = 0; i < 16; i++) {
        if (bss->supportedRates & (1 << i)) {
            if (bss->basicRates & (1 << i)) {
                FUN_022d8d40(dst + pos, (G_023165FC[i] | 0x80) & 0xff);
            } else {
                FUN_022d8d40(dst + pos, G_023165FC[i] & 0xff);
            }
            pos++;
        }
    }
    FUN_022d8d40(dst + 1, (pos - 2) & 0xff);
    return pos;
}
