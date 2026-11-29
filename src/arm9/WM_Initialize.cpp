//cpp
// decomp: module=unk_autoload_0 addr=0x0232ca9c name=WM_Initialize
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo)
{
    return WMi_Initialize(wmSysBuf, callback, dmaNo, 0);
}
