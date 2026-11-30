// decomp: module=arm7 addr=0x022ce538 name=WlRssi_Push
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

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
