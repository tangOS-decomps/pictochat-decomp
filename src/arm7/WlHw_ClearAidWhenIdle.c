// decomp: module=arm7 addr=0x022c3c50 name=WlHw_ClearAidWhenIdle
// flags: -O4,s -noThumb

// Waits, with interrupts off for each try, until the RF pins are not both
// set and W_RF_STATUS is not 5, 7 or 8, then clears W_AID_LOW.

#include "include/wl_mac_regs.h"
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
