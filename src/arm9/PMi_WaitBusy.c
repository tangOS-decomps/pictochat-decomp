// decomp: module=unk_autoload_0 addr=0x0233905c name=PMi_WaitBusy
// Default wait for the synchronous PM calls: spin until the ARM7 answers,
// pumping the PXI FIFO by hand when called from an IRQ handler.

#include "include/pm.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

#define OS_PROCMODE_IRQ 0x12

u32 ARMProcessorMode(void);

void PMi_WaitBusy(void)
{
    volatile BOOL *p = &G_023c3564.lock;

    if (G_023c3564.lock) {
        do {
            if (ARMProcessorMode() == OS_PROCMODE_IRQ) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*p);
    }
}
