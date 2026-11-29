//cpp
// decomp: module=unk_autoload_0 addr=0x0232e8b8 name=NNSi_SndInitResourceMgr
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNSi_SndInitResourceMgr(void)
{
    sSndResource.lockChannel = 0;
    sSndResource.allocCapture = 0;
    sSndResource.allocAlarm = 0;
}
