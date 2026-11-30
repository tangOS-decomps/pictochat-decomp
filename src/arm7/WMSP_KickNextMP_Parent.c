// decomp: module=arm7 addr=0x022d4328 name=WMSP_KickNextMP_Parent
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: a parent sends the next MP frame to the children in the
// request's poll bitmap (WMSP_SendMaMP, still FUN_022d4968).
void WMSP_KickNextMP_Parent(void *msg)
{
    if (wmspW.status->state == WM_STATE_MP_PARENT) {
        FUN_022d4968((u16)((u32 *)msg)[1]);
    }
}
