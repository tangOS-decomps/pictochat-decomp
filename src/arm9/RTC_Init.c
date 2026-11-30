// decomp: module=unk_autoload_0 addr=0x02339908 name=RTC_Init
// One-time setup: clear the request state and hook PXI tag 5 once the
// ARM7 side is listening.

#include "include/rtc.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

void RTC_Init(void)
{
    if (G_023c35a0.initialized) {
        return;
    }
    G_023c35a0.initialized = TRUE;

    G_023c35a0.lock = RTC_LOCK_OFF;
    G_023c35a0.callback = NULL;
    G_023c35a0.interrupt = NULL;
    G_023c35a0.buffer[0] = NULL;
    G_023c35a0.buffer[1] = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_RTC, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_RTC, (PXIFifoCallback)RtcCommonCallback);
}
