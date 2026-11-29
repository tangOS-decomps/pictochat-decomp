//cpp
// decomp: module=unk_autoload_0 addr=0x0232d9dc name=Nvram_OnPxiReply
#pragma thumb on
#include "include/nvram.h"

// PXI tag 4 callback: records the reply and wakes the command loop.
extern "C" u16 Nvram_OnPxiReply(u32 tag, u32 data, BOOL err)
{
    nvramState.result = (u8)data;
    nvramState.done = TRUE;
    if (err)
        nvramState.result = 0xff;
    return nvramState.result;
}
