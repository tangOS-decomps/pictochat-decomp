// decomp: module=unk_autoload_0 addr=0x023293d0 name=ChatComm_OnReceive
#include "include/comm_queue.h"

extern void FUN_023374b8(const void *src, void *dest, u32 size);

void ChatComm_OnReceive(u16 aid, const void *data, u32 length)
{
    CommSlot *slot = CommQueue_Push();

    FUN_0233746c(0, slot, sizeof(slot->data));
    FUN_023374b8(data, slot, length);
    slot->length = length;
}
