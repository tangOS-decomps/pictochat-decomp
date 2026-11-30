// decomp: module=arm7 addr=0x022d435c name=WMSP_KickNextMP_Child
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: a child sends its queued key data (WMSP_SendMaKeyData,
// still FUN_022d4470).
void WMSP_KickNextMP_Child(void *msg)
{
    if (wmspW.status->state == WM_STATE_MP_CHILD) {
        FUN_022d4470();
    }
}
