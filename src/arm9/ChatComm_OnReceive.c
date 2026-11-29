// decomp: module=unk_autoload_0 addr=0x023293d0 name=ChatComm_OnReceive
#include "include/comm_queue.h"
#include "include/nitro/mi/memory.h"

void ChatComm_OnReceive(u16 aid, const void *data, u32 length)
{
    CommSlot *slot = CommQueue_Push();

    MIi_CpuClearFast(0, slot, sizeof(slot->data));
    MIi_CpuCopyFast(data, slot, length);
    slot->length = length;
}
