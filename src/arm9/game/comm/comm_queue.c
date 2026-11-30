// flags: -O4,p
#include "include/comm_queue.h"
#include "include/nitro/os/interrupt.h"

#pragma push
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
#pragma pop

#pragma push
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
#pragma pop

/* readable = slots between the read and write cursors, allowing for the wrap.
   The sum is truncated back to 8 bits (the lsls/lsrs #24 pair). */
void CommQueue_SyncReadable(void)
{
    u8 write = G_023bd5c0.writeIndex;

    if (write < G_023bd5c0.readIndex) {
        write = write + COMM_SLOT_COUNT;
    }
    G_023bd5c0.readable = write - G_023bd5c0.readIndex;
}

// Recounts the slots Push has handed out from the two ring indices.

void CommQueue_SyncWritten(void)
{
    u8 v = G_023bd5c0.writeIndex;
    u32 saved = OS_DisableInterrupts();
    if (v < G_023bd5c0.readIndex) v = v + COMM_SLOT_COUNT;
    G_023bd5c0.written = v - G_023bd5c0.readIndex;
    OS_RestoreInterrupts(saved);
}
