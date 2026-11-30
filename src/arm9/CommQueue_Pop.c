#include "include/comm_queue.h"

#pragma optimize_for_size on

CommSlot *CommQueue_Pop(void)
{
    u8 index = G_023bd5c0.readIndex;

    if (G_023bd5c0.readable != 0) {
        G_023bd5c0.readable--;
        G_023bd5c0.readIndex = index + 1;
        G_023bd5c0.readIndex %= COMM_SLOT_COUNT;
        return &G_023a5500[index];
    }
    return NULL;
}
