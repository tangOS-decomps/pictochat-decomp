// decomp: module=arm7 addr=0x022d8bfc name=FUN_022d8bfc
// flags: -noThumb
// NOTE: verify with --size 0x20, not the batch's 0x18 - the ROM's own 2
// trailing literal-pool words (the WL work pointer, the tail-call target) sit
// right after `bx ip` and are part of the function's true byte range (same
// excluded-pool-word issue as OSi_SetTimerReserved/WlHw_WriteRf).
#include "include/wl_work_arm7.h"
#include "include/os_wram_arm7.h"

// Cancels WL_WORK->alarm[1], the one WlAlarm_WaitUsec waits on.
void FUN_022d8bfc(void)
{
    FUN_037fe090(&WL_WORK->alarm[1]);
}
