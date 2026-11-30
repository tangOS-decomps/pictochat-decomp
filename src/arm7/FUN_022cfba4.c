// decomp: module=arm7 addr=0x022cfba4 name=FUN_022cfba4
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

void FUN_022cfba4(void)
{
    WMSPWork *w = &wmspW;
    WlRequest *msg = FUN_037ca460(wmspW.arenaId, wmspW.heapHandle, 0x40);

    msg->code = 0x185;
    msg->length = 0;
    if (FUN_037c9e90(&wmspW.wlIndicationQ, msg, 0) == 0) {
        FUN_022cfa44(msg);
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x80;
            FUN_037d1464(ind);
        }
    }
}
