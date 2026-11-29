// decomp: module=unk_autoload_0 addr=0x023295ac name=CommQueue_Push
#include "include/comm_queue.h"

#pragma thumb on
#pragma optimize_for_size on

CommSlot *CommQueue_Push(void)
{
    u8 index = G_023bd5c0.writeIndex;

    if (G_023bd5c0.written < COMM_SLOT_COUNT) {
        G_023bd5c0.written++;
        G_023bd5c0.writeIndex = index + 1;
        G_023bd5c0.writeIndex %= COMM_SLOT_COUNT;
    }
    return &G_023a5500[index];
}
