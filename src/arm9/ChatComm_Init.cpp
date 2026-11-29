//cpp
// decomp: module=unk_autoload_0 addr=0x02328e1c name=ChatComm_Init
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

namespace CP15 { void FlushDataCache(u32 start, u32 size); }

extern "C" {

#define RECEIVE_BUFFER_SIZE 0x4000
#define SEND_QUEUE_SIZE 0x580

extern u8 G_023a1500[RECEIVE_BUFFER_SIZE];
extern u32 G_023a0f0c;
extern u8 G_023a0f70[SEND_QUEUE_SIZE];

void *Heap_AllocAligned(u32 size);
void Heap_Free(void *block);
void ChatComm_OnReceive(void);
void Comm_Init(int unk, void *(*alloc)(u32), void (*free)(void *));
void CommPort_SetReceiveCallback(void (*callback)(void));
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void FUN_02329524(void);

void ChatComm_Init(void)
{
    Comm_Init(2, Heap_AllocAligned, Heap_Free);
    CommPort_SetReceiveCallback(ChatComm_OnReceive);
    MIi_CpuClearFast(0, G_023a1500, sizeof(G_023a1500));
    G_023a0f0c = 0;
    MIi_CpuClearFast(0, G_023a0f70, sizeof(G_023a0f70));
    CP15::FlushDataCache((u32)G_023a0f70, sizeof(G_023a0f70));
    FUN_02329524();
}

}
