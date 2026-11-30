// decomp: module=unk_autoload_0 addr=0x023324d0 name=CARDi_OnFifoRecv
#include "include/card_request.h"
#include "include/nitro/card/card.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/os/thread.h"

// PXI handler for the card command channel: the ARM7 answered, so wake the
// thread that sent the command.
void CARDi_OnFifoRecv(PXIFifoTag tag, u32 data, BOOL err)
{
    if (tag == PXI_FIFO_TAG_FS && err) {
        CARDiCommonRequest *cmn = CARDi_REQUEST;

        cmn->common.flag &= ~CARD_STAT_WAITFOR7ACK;
        OS_WakeupThreadDirect(cmn->curThread);
    }
}
