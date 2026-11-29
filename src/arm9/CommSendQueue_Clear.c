// decomp: module=unk_autoload_0 addr=0x0232c0c4 name=CommSendQueue_Clear
#include "include/comm_state.h"

#pragma thumb on

void FUN_0232b854(CommRing *ring);

void CommSendQueue_Clear(void)
{
    G_023bd874 = FALSE;
    FUN_0232b854(&G_023bd878);
}
