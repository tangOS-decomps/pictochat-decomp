// decomp: module=unk_autoload_0 addr=0x023298a0 name=Comm_Release
#include "include/comm_link.h"
#include "include/comm_channel.h"

#pragma optimize_for_size on

void Comm_Release(void)
{
    G_023bd5e0.free(G_023bd5e0.work);
    CommLink_Release();
    CommChannels_Release();
    G_023bd5e0.alloc = NULL;
    G_023bd5e0.free = NULL;
}
