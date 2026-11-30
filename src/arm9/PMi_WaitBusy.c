// Default wait for the synchronous PM calls: spin until the ARM7 answers,
// pumping the PXI FIFO by hand when called from an IRQ handler.

#include "include/pm.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/os/system.h"

#pragma thumb on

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
