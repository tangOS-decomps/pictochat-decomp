//cpp
// decomp: module=unk_autoload_0 addr=0x0232c3bc name=FUN_0232c3bc
#include "include/wm_system.h"

extern "C" {

void FUN_0232c3bc(int apiId, void *callback)
{
    G_023bd8a0.wm9buf->callbackTable[apiId] = callback;
}

}
