//cpp
// decomp: module=unk_autoload_0 addr=0x0232c3bc name=WMi_SetCallbackTable
#include "include/wm_system.h"

extern "C" {

void WMi_SetCallbackTable(int apiId, void *callback)
{
    G_023bd8a0.wm9buf->callbackTable[apiId] = callback;
}

}
