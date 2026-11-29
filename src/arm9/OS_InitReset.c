// decomp: module=unk_autoload_0 addr=0x02332134 name=OS_InitReset
// flags: -noThumb
#include "include/game_common.h"

#define PXI_FIFO_TAG_OS 0xc
#define PXI_PROC_ARM7 1

extern u16 G_023c0b10;
#define OSi_IsInitReset G_023c0b10

void PXI_Init(void);                                    // PXI_Init
BOOL PXI_IsCallbackReady(int tag, int proc);                       // PXI_IsCallbackReady
void PXI_SetFifoRecvCallback(int tag, void (*callback)(u32 tag, u32 data, BOOL err));  // PXI_SetFifoRecvCallback
void OSi_CommonCallback(u32 tag, u32 data, BOOL err);

// Waits for the ARM7 side of the OS PXI channel and listens on it for the
// reset command.
void OS_InitReset(void)
{
    if (OSi_IsInitReset)
        return;

    OSi_IsInitReset = TRUE;
    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_OS, PXI_PROC_ARM7))
        ;
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_OS, OSi_CommonCallback);
}
