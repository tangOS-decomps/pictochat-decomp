// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_work_arm7.h"

// NONMATCHING: same instructions, size and pool as the ROM; only r1 and r2
// are swapped (the ROM keeps wmspW's base in r1 and the RSSI pool address in
// r2, this build the other way round). Tried at -O4,p, -O4,s and -O3, with a
// cast-free shift, a WMSPWork pointer local, a pool pointer local, the
// result folded back into rssi, an index local and a volatile pool access;
// the colouring never moves. (The older version also kept a stack frame the
// ROM does not have; the wmspW form lost that.) Counts as decompiled, not
// matched.

// Logs the low byte of rssi into the 32-entry ring, then folds it into the
// RSSI random pool the ARM9 reads (v ^ (pool << 1), XOR-folded by 16).
void WlRssi_Push(u32 rssi)
{
    wmspW.rssiHistory[wmspW.rssiIndex] = (u8)rssi;
    wmspW.rssiIndex = (wmspW.rssiIndex + 1) & 0x1f;
    u32 r = rssi ^ (u32)(WM_RSSI_POOL << 1);
    WM_RSSI_POOL = (u16)(r ^ (r >> 16));
}

#pragma push
// Fills the 32-entry RSSI ring with one value and rewinds its index.

#pragma opt_strength_reduction off

void WlRssi_Fill(u8 rssi)
{
    int i;
    for (i = 0; i < 0x20; i++) {
        wmspW.rssiHistory[i] = rssi;
    }
    wmspW.rssiIndex = 0;
}
#pragma pop

#pragma push
// 2.0/* strength-reduces this loop's index into a pointer induction variable
// (`add rP,rP,#1` walking the array); the ROM re-derives `base + i` each
// iteration and keeps i as its own counter. This pragma is the documented
// lever for exactly that (sm64ds-decomp notes 6e: opt_strength_reduction is
// one of the few pragmas mwccarm actually honours). Four natural loop
// rewrites (unsigned index, while-form, explicit pointer arithmetic, named
// byte temp) were tried first and none defeat the reduction.

#pragma opt_strength_reduction off

int WlRssi_GetAverage(void)
{
    int i;
    u32 sum = 0;
    for (i = 0; i < 0x20; i++) {
        sum += wmspW.rssiHistory[i];
    }
    return FUN_023018a0(sum >> 5);
}
#pragma pop

// Buckets an RSSI value into link level 0-3. The band widths depend on the
// platform byte of the parent we are connected to: 8 uses the wide bands
// (0x16 / 0x1c / 0x22), everything else the narrow ones (8 / 0xe / 0x14).
// Every arm returns through r0 in place, which is what gives the ROM its
// chain of movlo/bxlo pairs.
// NOTE: verify with --size 0x68, not funcs.json's 0x64 - the stated size
// excludes this function's own trailing pool word.
u32 WlRssi_ToLinkLevel(u32 rssi)
{
    if (wmspW.wm7buf->connectPInfo.gameInfo.platform == 8) {
        if (rssi < 0x16) {
            return 0;
        }
        if (rssi < 0x1c) {
            return 1;
        }
        if (rssi < 0x22) {
            return 2;
        }
        return 3;
    }

    if (rssi < 8) {
        return 0;
    }
    if (rssi < 0xe) {
        return 1;
    }
    if (rssi < 0x14) {
        return 2;
    }
    return 3;
}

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
