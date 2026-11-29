// decomp: module=unk_autoload_0 addr=0x023296d8 name=Comm_Init
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

#define COMM_WORK_SIZE 0xf00
#define COMM_WORK_ALIGN 0x20

void FUN_02331c10(void);
void FUN_02331d84(void);
BOOL FUN_02329a5c(void);
void CommChannels_Init(int a, int b);
void CommLink_Init(void);
void Comm_Release(void);

BOOL Comm_Init(u16 unk, void *(*alloc)(u32 size, u32 align), void (*free)(void *block))
{
    FUN_02331c10();
    FUN_02331d84();
    G_023bd5e0.retryCount = 0;
    if (FUN_0232996c() == 0) {
        G_023bd5e0.unk_0 = unk;
        G_023bd5e0.alloc = alloc;
        G_023bd5e0.free = free;
        G_023bd5e0.unk_8 = TRUE;
        G_023bd5e0.unk_4 = alloc(COMM_WORK_SIZE, COMM_WORK_ALIGN);
        if (FUN_02329a5c()) {
            CommChannels_Init(4, 8);
            CommLink_Init();
            return TRUE;
        }
        Comm_Release();
    }
    return FALSE;
}
