// flags: -O4,p -noThumb
#include "include/nitro/os/valarm.h"
#include "include/nitro/card/card.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/exception.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/ownerInfo.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"

// Spins with interrupts off (IME = 0) until the display reaches line 0.

asm void OSi_WaitVCount0(void)
{
    mov r12, #0x04000000
    ldr r1, [r12, #0x208]       // REG_IME
    str r12, [r12, #0x208]      // low bit clear: IME off
wait:
    ldrh r0, [r12, #6]          // REG_VCOUNT
    cmp r0, #0
    bne wait
    str r1, [r12, #0x208]
    bx lr
}

#pragma push
#pragma thumb on
// Start-up of the OS layer, in dependency order. The FUN_ calls are other
// SDK init routines not matched yet.
void OS_Init(void)
{
    PXI_Init();
    OS_InitArena();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitResourceOwners();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_WaitVCount0();
}
#pragma pop
