// flags: -O4,p
#include "include/card_pullout.h"
#include "include/nitro/card/card.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/os/system.h"
#include "include/nds/types.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/os/systemCall.h"

void CARD_InitPulledOutCallback(void)
{
    PXI_Init();
    CARDi_PullOut.slotResetCount = 0;
    CARDi_PullOut.isPulledOut = FALSE;
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PULLED_OUT, CARDi_PulledOutCallback);
    CARDi_PullOut.callback = NULL;
}

// PXI handler for the pull-out channel.
void CARDi_PulledOutCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u32 command = data & CARD_PXI_COMMAND_MASK;

    if (command == CARD_PXI_COMMAND_PULLED_OUT) {
        if (!CARDi_PullOut.isPulledOut) {
            int terminate = TRUE;

            CARDi_PullOut.isPulledOut = TRUE;
            CARDi_NotifyEvent(CARD_EVENT_PULLEDOUT, NULL);
            if (CARDi_PullOut.callback != NULL)
                terminate = CARDi_PullOut.callback();
            if (terminate)
                CARD_TerminateForPulledOut();
        }
    } else if (command == CARD_PXI_COMMAND_RESET_SLOT) {
        CARDi_PullOut.slotResetCount++;
        CARDi_PullOut.isPulledOut = FALSE;
        CARDi_NotifyEvent(CARD_EVENT_SLOTRESET, NULL);
    } else {
        OSi_TerminateAfterExitHook();
    }
}

#define PM_RESULT_SUCCESS 0
#define PM_RESULT_BUSY 4

// Set by the launcher when the system should power off once the card is pulled.
#define OS_SHUTDOWN_FLAG (*(volatile u16 *)0x02ffffa8)

// Card pulled out: power off if possible, otherwise stop the program.
void CARD_TerminateForPulledOut(void)
{
    int fallback = 1;

    if ((OS_SHUTDOWN_FLAG & 0x8000) >> 15) {
        u32 result = PM_ForceToPowerOff();
        while (result == PM_RESULT_BUSY) {
            OS_SpinWaitSysCycles(0x51d23);
            result = PM_ForceToPowerOff();
        }
        if (result == PM_RESULT_SUCCESS)
            fallback = 0;
    }
    if (fallback)
        CARDi_SendPxiWord(1, 1);    // tell the ARM7 to stop instead
    MI_StopAllDma();
    OSi_TerminateAfterExitHook();
}

// Sends one word to the ARM7's card handler, retrying until the FIFO takes it.
void CARDi_SendPxiWord(u32 data, s32 retryWait)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CARD, data, 0) != 0)
        SVC_WaitByLoop(retryWait);
}
