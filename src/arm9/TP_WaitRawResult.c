// decomp: module=unk_autoload_0 addr=0x02338dcc name=TP_WaitRawResult

// Waits for the pending single-sample request, then hands back the raw
// sample. Returns 1 if the request failed.

#include "include/tp.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

u32 TP_WaitRawResult(TPData *result)
{
    TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_SAMPLING);

    if (G_023c3528.err_flg & TP_REQUEST_COMMAND_FLAG_SAMPLING) {
        return 1;
    }
    *result = G_023c3528.buf;
    return 0;
}
