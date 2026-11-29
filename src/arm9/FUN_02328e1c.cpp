//cpp
// decomp: module=unk_autoload_0 addr=0x02328e1c name=FUN_02328e1c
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

void *FUN_023230e0(u32 size);
void FUN_023230f8(void *block);
void FUN_023293d0(void);
void FUN_023296d8(int unk, void *(*alloc)(u32), void (*free)(void *));
void FUN_0232b9cc(void (*callback)(void));
void FUN_0233746c(u32 value, void *dest, u32 size);
void FUN_02329524(void);

void FUN_02328e1c(void)
{
    FUN_023296d8(2, FUN_023230e0, FUN_023230f8);
    FUN_0232b9cc(FUN_023293d0);
    FUN_0233746c(0, G_023a1500, sizeof(G_023a1500));
    G_023a0f0c = 0;
    FUN_0233746c(0, G_023a0f70, sizeof(G_023a0f70));
    CP15::FlushDataCache((u32)G_023a0f70, sizeof(G_023a0f70));
    FUN_02329524();
}

}
