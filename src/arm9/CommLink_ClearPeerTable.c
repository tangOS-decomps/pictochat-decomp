// decomp: module=unk_autoload_0 addr=0x0232aa0c name=CommLink_ClearPeerTable
#include "include/comm_state.h"

#pragma thumb on

void MIi_CpuClear16(u32 value, void *dest, u32 size);

void CommLink_ClearPeerTable(void)
{
    if (G_023bd698.unk_14 != 0) {
        MIi_CpuClear16(0, G_023bd754, sizeof(G_023bd754));
    } else {
        MIi_CpuClear16(0, G_023bd7b4, sizeof(G_023bd7b4));
    }
}
