// decomp: module=arm7 addr=0x022cfa44 name=FUN_022cfa44
// flags: -noThumb
#include "include/wm_sp_arm7.h"

void FUN_022cfa44(void *msg)
{
    u32 state = FUN_037cb520();
    FUN_037ca570(wmspW.arenaId, wmspW.heapHandle, msg);
    FUN_037cb534(state);
}
