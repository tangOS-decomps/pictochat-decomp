// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Writes the SSID element (id 0, length, SSID bytes) of the current BSS to
// dst and returns the bytes written.

extern void WlMem_WriteByte(unsigned char *addr, unsigned int value);
extern unsigned int WlMem_ReadByte(const unsigned char *addr);

unsigned int WlIe_WriteSsid(unsigned char *dst)
{
    WlMacState *bss = &WL_WORK->mac;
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

//
// Writes the supported-rates element (id 1) of the current BSS to dst: one
// byte per supported rate from G_023165FC, with 0x80 set on basic rates.
// Returns the bytes written.

extern const unsigned short G_023165FC[16];

unsigned int WlIe_WriteRates(unsigned char *dst)
{
    WlMacState *bss = &WL_WORK->mac;
    unsigned int pos = 0;
    unsigned int i;

    WlMem_WriteByte(dst, 1);
    pos += 2;
    for (i = 0; i < 16; i++) {
        if (bss->supportedRates & (1 << i)) {
            if (bss->basicRates & (1 << i)) {
                WlMem_WriteByte(dst + pos, (G_023165FC[i] | 0x80) & 0xff);
            } else {
                WlMem_WriteByte(dst + pos, G_023165FC[i] & 0xff);
            }
            pos++;
        }
    }
    WlMem_WriteByte(dst + 1, (pos - 2) & 0xff);
    return pos;
}
