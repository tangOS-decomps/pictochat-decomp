#pragma thumb on
#include "include/nns_snd.h"

void NNSi_SndFreeAlarm(int alarmNo)
{
    sSndResource.allocAlarm &= ~(1 << alarmNo);
}
