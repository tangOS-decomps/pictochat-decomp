// decomp: module=unk_autoload_0 addr=0x023295e4 name=CommQueue_SyncReadable
#include "include/comm_queue.h"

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
