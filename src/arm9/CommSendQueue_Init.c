// decomp: module=unk_autoload_0 addr=0x0232c098 name=CommSendQueue_Init
#include "include/comm_state.h"

#pragma thumb on

#define SEND_QUEUE_COUNT 0x40

void CommRing_Init(CommRing *ring, u32 itemSize, u16 count);

void CommSendQueue_Init(void)
{
    G_023bd874 = FALSE;
    CommRing_Init(&G_023bd878, sizeof(CommSendItem), SEND_QUEUE_COUNT);
}
