// decomp: module=arm7 addr=0x022ce6b8 name=FUN_022ce6b8
#include "include/wm_sp_arm7.h"
#include "include/wl_work_arm7.h"

void FUN_022ce6b8(void)
{
    u32 state = FUN_037cb520();
    FUN_037c9d2c();
    FUN_037c9b84((OSThread *)0x03807134, wmspW.mpPriority[0]);
    FUN_037c9b84(WlWork_GetThread(), wmspW.mpPriority[1]);
    FUN_037c9b84((OSThread *)0x03807090, wmspW.mpPriority[2]);
    FUN_037c9d64();
    FUN_037cb534(state);
}
