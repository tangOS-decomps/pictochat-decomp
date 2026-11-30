// decomp: module=unk_autoload_0 addr=0x02328e1c name=ChatComm_Init
#include "include/game_heap.h"
#include "include/comm_port.h"
#include "include/comm_queue.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/comm_state.h"

#pragma optimize_for_size on

void ChatComm_OnReceive(u16 aid, const void *data, u32 length);

void ChatComm_Init(void)
{
    Comm_Init(2, Heap_AllocAligned, Heap_Free);
    CommPort_SetReceiveCallback(ChatComm_OnReceive);
    MIi_CpuClearFast(0, G_023a1500, sizeof(G_023a1500));
    G_023a0f0c = FALSE;
    MIi_CpuClearFast(0, G_023a0f70, sizeof(G_023a0f70));
    DC_StoreRange(G_023a0f70, sizeof(G_023a0f70));
    FUN_02329524();
}
