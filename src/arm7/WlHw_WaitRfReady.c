// decomp: module=arm7 addr=0x022c3cf0 name=WlHw_WaitRfReady
// flags: -O4,s -noThumb

// Polls W_RF_BUSY bit 0 up to 0x2800 times. Returns 0 once the RF chip
// is free, 1 on timeout.

#include "include/wl_mac_regs.h"
#define W_RF_BUSY WL_MAC_REG(0x180)
int WlHw_WaitRfReady(void)
{
    unsigned int i;
    for (i = 0; i < 0x2800; i++) {
        if ((W_RF_BUSY & 1) == 0)
            return 0;
    }
    return 1;
}
