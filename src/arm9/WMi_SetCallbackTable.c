// decomp: module=unk_autoload_0 addr=0x0232c3bc name=WMi_SetCallbackTable
#include "include/wm_system.h"
#include "include/nitro/wm/wm.h"

void WMi_SetCallbackTable(int apiId, WMCallbackFunc callback)
{
    G_023bd8a0.wm9buf->callbackTable[apiId] = callback;
}

