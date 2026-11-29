//cpp
// decomp: module=unk_autoload_0 addr=0x023382f8 name=PXI_IsCallbackReady
// TRUE once CPU `proc` has installed a receive callback for `fifotag`.

#include "include/pxi_fifo.h"

#pragma thumb on

extern "C" {

BOOL PXI_IsCallbackReady(int fifotag, int proc)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    BOOL ready = TRUE;

    if ((work->pxiHandleChecker[proc] & (1u << fifotag)) == 0) {
        ready = FALSE;
    }
    return ready;
}

}
