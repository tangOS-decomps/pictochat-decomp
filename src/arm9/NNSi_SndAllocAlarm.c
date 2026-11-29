// decomp: module=unk_autoload_0 addr=0x0232e878 name=NNSi_SndAllocAlarm
#include "include/nns_snd.h"

// Returns the number of a free SND alarm and marks it used, or -1.
int NNSi_SndAllocAlarm(void)
{
    int alarmNo;
    u32 bit = 1;

    for (alarmNo = 0; alarmNo < SND_ALARM_NUM; alarmNo++, bit <<= 1) {
        if ((sSndResource.allocAlarm & bit) == 0) {
            sSndResource.allocAlarm |= bit;
            return alarmNo;
        }
    }
    return -1;
}
