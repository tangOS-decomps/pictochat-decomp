//cpp
// decomp: module=unk_autoload_0 addr=0x0232e8a4 name=NNSi_SndFreeAlarm
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNSi_SndFreeAlarm(int alarmNo)
{
    sSndResource.allocAlarm &= ~(1 << alarmNo);
}
