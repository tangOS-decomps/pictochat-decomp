// decomp: module=unk_autoload_0 addr=0x02339084 name=PMi_ForceWaitBusy
// Wait used while forcing power-off: also pumps the PXI FIFO whenever
// interrupts are masked, since the reply could never arrive otherwise.

#include "include/pm.h"

#pragma thumb on

#define OS_INTRMODE_IRQ_DISABLE 0x80
#define REG_IME (*(volatile u16 *)0x04000208)

u32 OS_GetCpsrIrq(void);
void PXIi_HandlerRecvFifoNotEmpty(void);

void PMi_ForceWaitBusy(void)
{
    volatile BOOL *p = &G_023c3564.lock;

    if (G_023c3564.lock) {
        do {
            if (OS_GetCpsrIrq() == OS_INTRMODE_IRQ_DISABLE || REG_IME == 0) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*p);
    }
}
