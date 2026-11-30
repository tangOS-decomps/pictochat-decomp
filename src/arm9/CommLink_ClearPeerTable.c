// decomp: module=unk_autoload_0 addr=0x0232aa0c name=CommLink_ClearPeerTable
#include "include/comm_link.h"
#include "include/nitro/mi/memory.h"

void CommLink_ClearPeerTable(void)
{
    if (G_023bd698.rejoining != 0) {
        MIi_CpuClear16(0, G_023bd754, sizeof(G_023bd754));
    } else {
        MIi_CpuClear16(0, G_023bd7b4, sizeof(G_023bd7b4));
    }
}
