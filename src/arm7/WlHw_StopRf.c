// decomp: module=arm7 addr=0x022d7d30 name=WlHw_StopRf
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Shuts a capture/camera block down: optionally issues the 0xc008 command when
// the state word at +0x5f8 of the global context says 2, then bangs the DSi
// extended-I/O registers at 0x04808158/0x0480815c/0x04808168/0x04808036.

extern void WlHw_WriteRf(int cmd);
extern void WlHw_WriteBb(int reg, int value);

extern int G_0380fff4;

void WlHw_StopRf(void)
{
    unsigned char *base = (unsigned char *)G_0380fff4 + 0x500;

    if (*(unsigned short *)(base + 0xf8) == 2) {
        WlHw_WriteRf(0xc008);
    }

    *(volatile unsigned short *)0x04808158 = 0x601e;
    FUN_037c849c();
    WlHw_WriteBb(0x1e, *(volatile unsigned short *)0x0480815c | 0x3f);
    *(volatile unsigned short *)0x04808168 = 0x800d;
    *(volatile unsigned short *)0x04808036 = 1;
}
