// decomp: module=arm7 addr=0x022c3cbc name=WlHw_WaitBbReady
// flags: -O4,s -noThumb

// Polls W_BB_BUSY bit 0 up to 0x2800 times. Returns 0 once the baseband
// is free, 1 on timeout.

#include "include/wl_mac_regs.h"
#define W_BB_BUSY WL_MAC_REG(0x15e)
int WlHw_WaitBbReady(void)
{
    unsigned int i;
    for (i = 0; i < 0x2800; i++) {
        if ((W_BB_BUSY & 1) == 0)
            return 0;
    }
    return 1;
}
