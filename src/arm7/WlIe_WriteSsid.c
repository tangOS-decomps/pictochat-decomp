// decomp: module=arm7 addr=0x022e0078 name=WlIe_WriteSsid
// flags: -O4,s -noThumb
//
// Writes the SSID element (id 0, length, SSID bytes) of the current BSS to
// dst and returns the bytes written.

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

unsigned int WlIe_WriteSsid(unsigned char *dst)
{
    WlBssInfo *bss = &WL_WORK->bss;
    unsigned int pos = 0;
    unsigned int length = bss->ssidLength;
    unsigned int i;

    FUN_022d8d40(dst, pos);
    FUN_022d8d40(dst + 1, length & 0xff);
    pos += 2;
    for (i = 0; i < length; i++) {
        FUN_022d8d40(dst + pos, FUN_022d8d6c(bss->ssid + i));
        pos++;
    }
    return pos;
}
