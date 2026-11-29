// decomp: module=unk_autoload_0 addr=0x023298a0 name=Comm_Release
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

void FUN_0232a304(void);
void FUN_02329c94(void);

void Comm_Release(void)
{
    G_023bd5e0.free(G_023bd5e0.unk_4);
    FUN_0232a304();
    FUN_02329c94();
    G_023bd5e0.alloc = NULL;
    G_023bd5e0.free = NULL;
}
