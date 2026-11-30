// decomp: module=arm7 addr=0x022cfa90 name=FUN_022cfa90
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

void FUN_022cfa90(void)
{
    WMStatus *status = wmspW.status;
    WMRequestSlot *req = FUN_022ce718();
    int r;
    if (req != NULL) {
        req->apiid = 0x2d;
        req->arg[0] = status->mp_prevPollBitmap;
        r = FUN_037c9e90(&wmspW.requestQ, req, 0);
    } else {
        r = 0;
    }
    if (r != 0) {
        status->mp_resumeFlag = 1;
        return;
    }
    u16 *ind = FUN_037d14bc();
    ind[0] = 0x80;
    ind[1] = 8;
    ind[2] = 0x16;
    ind[3] = 0x2d;
    FUN_037d1464(ind);
}
