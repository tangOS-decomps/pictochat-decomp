// decomp: module=unk_autoload_0 addr=0x02329600 name=CommQueue_SyncWritten
#include "include/comm_queue.h"
#include "include/nitro/os/interrupt.h"

// Recounts the slots Push has handed out from the two ring indices.

#pragma thumb on

void CommQueue_SyncWritten(void)
{
    u8 v = G_023bd5c0.writeIndex;
    u32 saved = OS_DisableInterrupts();
    if (v < G_023bd5c0.readIndex) v = v + COMM_SLOT_COUNT;
    G_023bd5c0.written = v - G_023bd5c0.readIndex;
    OS_RestoreInterrupts(saved);
}
