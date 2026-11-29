// ==========================================================
// C++ Class Implementation: ChatContext
// ==========================================================
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"

// --- GetContextField14.cpp ---
// decomp: module=unk_autoload_0 addr=0x023381a8 name=GetContextField14
int GetContextField14(int *p)
{
    return p[14];
}

// --- CTRDGi_InitTaskInfo ---
// decomp: module=unk_autoload_0 addr=0x02332c68 name=CTRDGi_InitTaskInfo
// Clears one Game Pak task request (sizeof(CTRDGTaskInfo) = 0x24) with
// MI_CpuFill8 (MI_CpuFill8). Ghidra's size (8) leaves out the pool word.

int CTRDGi_InitTaskInfo(int info) {
    return MI_CpuFill8(info, 0, 0x24);
}

