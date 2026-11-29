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

extern void WlMem_WriteByte(unsigned char *addr, unsigned int value);
extern unsigned int WlMem_ReadByte(const unsigned char *addr);

unsigned int WlIe_WriteSsid(unsigned char *dst)
{
    WlBssInfo *bss = &WL_WORK->bss;
    unsigned int pos = 0;
    unsigned int length = bss->ssidLength;
    unsigned int i;

    WlMem_WriteByte(dst, pos);
    WlMem_WriteByte(dst + 1, length & 0xff);
    pos += 2;
    for (i = 0; i < length; i++) {
        WlMem_WriteByte(dst + pos, WlMem_ReadByte(bss->ssid + i));
        pos++;
    }
    return pos;
}
