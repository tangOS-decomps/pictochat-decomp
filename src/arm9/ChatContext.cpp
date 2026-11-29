//cpp
extern "C" {
// ==========================================================
// C++ Class Implementation: ChatContext
// ==========================================================

// --- GetContextField14.cpp ---
// decomp: module=unk_autoload_0 addr=0x023381a8 name=GetContextField14
int GetContextField14(int *p)
{
    return p[14];
}

// --- CTRDGi_InitTaskInfo ---
// decomp: module=unk_autoload_0 addr=0x02332c68 name=CTRDGi_InitTaskInfo
// Clears one Game Pak task request (sizeof(CTRDGTaskInfo) = 0x24) with
// MI_CpuFill8 (FUN_023374f0). Ghidra's size (8) leaves out the pool word.
extern int FUN_023374f0(int, int, int);

int CTRDGi_InitTaskInfo(int info) {
    return FUN_023374f0(info, 0, 0x24);
}


}
