// decomp: module=arm7 addr=0x022d4384 name=WMSP_KickNextMP_Resume
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: a parent re-sends the MP frame to the children in the
// request's poll bitmap.
void WMSP_KickNextMP_Resume(void *msg)
{
    if (wmspW.status->state == WM_STATE_MP_PARENT) {
        WMSP_ResumeMaMP((u16)((u32 *)msg)[1]);
    }
}
