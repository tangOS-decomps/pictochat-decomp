// decomp: module=arm7 addr=0x022cfb24 name=FUN_022cfb24
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

void FUN_022cfb24(int param)
{
    WMRequestSlot *req = FUN_022ce718();
    WMSPWork *w = &wmspW;
    int r;
    if (req != NULL) {
        req->apiid = 0x2b;
        req->arg[0] = param;
        r = FUN_037c9e90(&w->requestQ, req, 0);
    } else {
        r = 0;
    }
    if (r == 0) {
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x2b;
            FUN_037d1464(ind);
        }
    }
}
