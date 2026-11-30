// decomp: module=arm7 addr=0x022ce25c name=FUN_022ce25c
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Posts a request to the WM request queue when the caller's status word is
// clear, and if the post fails while the ARM9 buffer is set up, sends the
// ARM9 a reply (id = the request's api id, length 8) instead.
void FUN_022ce25c(void *unused, u16 *msg, int status)
{
    u16 *ind;

    if (status == 0) {
        if (FUN_037c9e90(&wmspW.requestQ, msg, 0) == 0) {
            if (wmspW.wm7buf != NULL) {
                ind = FUN_037d14bc();
                ind[0] = msg[0];
                ind[1] = 8;
                ind[2] = 0;
                ind[3] = 0;
                FUN_037d1464(ind);
            }
        }
    }
}
