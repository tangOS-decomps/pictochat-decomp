// decomp: module=arm7 addr=0x022c4714 name=OS_InitIrqTable
// flags: -noThumb
// size: 0x24 - includes the two trailing pool words; Ghidra's cached 0x1c
// stops at `bx lr` (see notes/pictochat-layout.md).
#include "include/nitro/os/interrupt.h"

// Empties the queue of threads waiting in OS_WaitIrq and resets the V-blank
// counter in the shared system area.

void OS_InitIrqTable(void)
{
    OSi_IrqThreadQueue.tail = NULL;
    OSi_IrqThreadQueue.head = NULL;
    HW_VBLANK_COUNT = 0;
}
