// decomp: module=arm7 addr=0x022d8078 name=WlWork_DropLink
// flags: -O4,s -noThumb
// Shuts the wireless block down: clears the busy flag, stops the hardware,
// masks the WiFi power register and frees the pending transfer handle.
#include "include/os_wram_arm7.h"

extern void WlTx_CancelAid(int handle);
extern void FUN_022d9c60(int handle, int reason);

void WlWork_DropLink(void)
{
    unsigned char *p = *(unsigned char **)0x0380fff4 + 0x344;

    *(unsigned short *)(p + 0x6a) = 0;
    FUN_037c8430();
    *(unsigned short *)0x0480802a = 0;
    if (*(unsigned short *)(p + 0x88) != 0) {
        WlTx_CancelAid(*(unsigned short *)(p + 0x88));
        FUN_022d9c60(*(unsigned short *)(p + 0x88), 0x20);
        *(unsigned short *)(p + 0x88) = 0;
    }
}
