#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"

// Clears one Game Pak task request (sizeof(CTRDGTaskInfo) = 0x24); the SDK's
// MI_CpuClear8 is MI_CpuFill8 with 0. Ghidra's size (8) leaves out the pool word.
void CTRDGi_InitTaskInfo(CTRDGTaskInfo *pt)
{
    MI_CpuFill8(pt, 0, sizeof(CTRDGTaskInfo));
}
