//cpp
// decomp: module=unk_autoload_0 addr=0x0232da8c name=Logo_StreamInit
#pragma thumb on
#include "include/logo.h"

extern "C" u32 Logo_StreamReadWord(const u8 *devicep);

// The stream is plain memory, so its header is just the first word.
extern "C" int Logo_StreamInit(const u8 *devicep, void *ramp, const void *paramp)
{
    if (paramp != 0)
        return Logo_StreamReadWord(devicep);
    return 0;
}
