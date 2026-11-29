// decomp: module=unk_autoload_0 addr=0x02338d6c name=TP_RequestSamplingAsync
// Asks the ARM7 for one touch sample; the result arrives in TPi_TPCallback.

#include "include/tp.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

static inline BOOL TPi_SamplingNow(void)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TOUCHPANEL,
                           SPI_PXI_START_BIT | SPI_PXI_END_BIT | (SPI_PXI_COMMAND_TP_SAMPLING << 8), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

void TP_RequestSamplingAsync(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (TPi_SamplingNow() == FALSE) {
        OS_RestoreInterrupts(enabled);
        G_023c3528.err_flg |= TP_REQUEST_COMMAND_FLAG_SAMPLING;
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(SPI_PXI_COMMAND_TP_SAMPLING, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }

    G_023c3528.command_flg |= TP_REQUEST_COMMAND_FLAG_SAMPLING;
    G_023c3528.err_flg &= ~TP_REQUEST_COMMAND_FLAG_SAMPLING;
    OS_RestoreInterrupts(enabled);
}
