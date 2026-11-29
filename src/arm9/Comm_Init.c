// decomp: module=unk_autoload_0 addr=0x023296d8 name=Comm_Init
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

#pragma thumb on
#pragma optimize_for_size on

#define COMM_WORK_SIZE 0xf00
#define COMM_WORK_ALIGN 0x20

BOOL Comm_InitializeWM(void);
void CommChannels_Init(int a, int b);
void CommLink_Init(void);
void Comm_Release(void);

BOOL Comm_Init(u16 unk, void *(*alloc)(u32 size, u32 align), void (*free)(void *block))
{
    OS_InitTick();
    OS_InitAlarm();
    G_023bd5e0.retryCount = 0;
    if (Comm_GetState() == 0) {
        G_023bd5e0.dmaNo = unk;
        G_023bd5e0.alloc = alloc;
        G_023bd5e0.free = free;
        G_023bd5e0.endMode = TRUE;
        G_023bd5e0.work = alloc(COMM_WORK_SIZE, COMM_WORK_ALIGN);
        if (Comm_InitializeWM()) {
            CommChannels_Init(4, 8);
            CommLink_Init();
            return TRUE;
        }
        Comm_Release();
    }
    return FALSE;
}
