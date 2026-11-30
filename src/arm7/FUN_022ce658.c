// decomp: module=arm7 addr=0x022ce658 name=FUN_022ce658
// flags: -noThumb
//
// Restores the normal thread priorities: with interrupts off and the
// scheduler stopped (OS_DisableScheduler, FUN_037c9d2c), sets the two fixed
// threads at 0x03807090 / 0x03807134 and the WL thread (WlWork_GetThread) back
// to wmspW.normalPriority[2] / [0] / [1] with OS_SetThreadPriority
// (FUN_037c9b84), then restarts the scheduler (FUN_037c9d64).
//
// History: was parked NONMATCHING on the grounds that the target reloads the
// wmspW base pool constant fresh before each of the 3 field accesses (3
// separate `ldr rX,[pc,#N]` of the same 0x023190dc) while -O4 CSE cached it
// in a callee-saved register across the intervening calls, needing 2-3 more
// callee-saved registers (push {r4,r5,r6,lr} vs the target's {r4,lr}). Three
// phrasings were tried and it was recorded as a real optimizer floor. It was
// not: that verdict was reached at mwccarm dsi/1.3, and this ROM is built by
// 2.0/* (notes/setup-mwccarm.md). This file compiles BYTE-EXACT on
// 2.0/sp1..2.0/sp2p4 completely unchanged - no source edit was ever needed,
// only the correct toolchain.
#include "include/wm_sp_arm7.h"
#include "include/wl_work_arm7.h"

void FUN_022ce658(void)
{
    u32 state = FUN_037cb520();
    FUN_037c9d2c();
    FUN_037c9b84((OSThread *)0x03807090, wmspW.normalPriority[2]);
    FUN_037c9b84(WlWork_GetThread(), wmspW.normalPriority[1]);
    FUN_037c9b84((OSThread *)0x03807134, wmspW.normalPriority[0]);
    FUN_037c9d64();
    FUN_037cb534(state);
}
