// Two small functions that share this file: a context field getter and the
// CTRDG task-request reset.
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"
#include "include/nns_sndarc.h"

// --- GetContextField14 ---
// decomp: module=unk_autoload_0 addr=0x023381a8 name=GetContextField14
// SND_GetWaveDataCount under its placeholder name.
u32 GetContextField14(const SNDWaveArc *waveArc)
{
    return waveArc->waveCount;
}

// --- CTRDGi_InitTaskInfo ---
// decomp: module=unk_autoload_0 addr=0x02332c68 name=CTRDGi_InitTaskInfo
// Clears one Game Pak task request (sizeof(CTRDGTaskInfo) = 0x24); the SDK's
// MI_CpuClear8 is MI_CpuFill8 with 0. Ghidra's size (8) leaves out the pool word.
void CTRDGi_InitTaskInfo(CTRDGTaskInfo *pt)
{
    MI_CpuFill8(pt, 0, sizeof(CTRDGTaskInfo));
}

