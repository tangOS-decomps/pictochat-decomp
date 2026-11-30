// flags: -O4,s -noThumb
#include "include/wl_mac_regs.h"

// Waits, with interrupts off for each try, until the RF pins are not both
// set and W_RF_STATUS is not 5, 7 or 8, then clears W_AID_LOW.

#define REG_IME         (*(volatile unsigned short *)0x04000208)
#define W_RF_PINS       WL_MAC_REG(0x19c)
#define W_RF_STATUS     WL_MAC_REG(0x214)
void WlHw_ClearAidWhenIdle(void)
{
    unsigned short ime;
    unsigned short prev;
    unsigned short status;
    int waiting = 1;

    while (waiting) {
        ime = REG_IME;
        REG_IME = 0;
        if ((W_RF_PINS & 3) != 3 && (status = W_RF_STATUS) != 5 && status != 7 && status != 8) {
            W_AID_LOW = 0;
            waiting = 0;
        }
        prev = REG_IME;
        REG_IME = ime;
    }
}

// Polls W_BB_BUSY bit 0 up to 0x2800 times. Returns 0 once the baseband
// is free, 1 on timeout.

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

// Polls W_RF_BUSY bit 0 up to 0x2800 times. Returns 0 once the RF chip
// is free, 1 on timeout.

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
