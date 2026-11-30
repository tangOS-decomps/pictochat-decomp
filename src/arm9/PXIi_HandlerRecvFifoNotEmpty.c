// decomp: module=unk_autoload_0 addr=0x02338390 name=PXIi_HandlerRecvFifoNotEmpty
// FIFO receive interrupt: drains the FIFO, handing each word to its tag's
// callback. A word for a tag with no callback is bounced back with the error
// bit set so the sender knows nobody is listening.

#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    PXIFifoMessage fifomsg;
    int result;
    int tag;

    while (TRUE) {
        result = PXIi_GetFromFifo(&fifomsg.raw);
        if (result == PXI_FIFO_FAIL_RECV_EMPTY) {
            break;
        }
        if (result == PXI_FIFO_FAIL_RECV_ERR) {
            continue;
        }

        tag = fifomsg.e.tag;
        if (tag == 0) {
            continue;
        }

        if (PXIi_FifoRecvCallbackTable[tag] != NULL) {
            PXIi_FifoRecvCallbackTable[tag](tag, fifomsg.e.data, fifomsg.e.err);
        } else if (!fifomsg.e.err) {
            fifomsg.e.err = TRUE;
            PXIi_SetToFifo(fifomsg.raw);
        }
    }
}

