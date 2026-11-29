// decomp: module=unk_autoload_0 addr=0x0232a8a0 name=FUN_0232a8a0
#include "include/comm_state.h"

void CommLink_SendPeerTable(void);

void FUN_0232a8a0(void *arg)
{
    G_023bd698.unk_20 = 0;
    if (G_023bd698.unk_24 != 0) {
        CommLink_SendPeerTable();
    }
}
