// flags: -O4,p
#include "include/nitro/os/system.h"
#include "include/game_common.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
#pragma thumb on

// How the program was started (card, download play, ...).
unsigned short OS_GetBootType(void)
{
    return OS_GetBootInfo()->bootType;
}
#pragma pop

// Boot information the launcher leaves in main RAM (HW_WM_BOOT_BUF).

extern OSBootInfo G_02fffc40;

const OSBootInfo *OS_GetBootInfo(void)
{
    return &G_02fffc40;
}

#pragma push
#pragma thumb off
extern u16 G_023c0b10;
#define OSi_IsInitReset G_023c0b10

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
#pragma pop
