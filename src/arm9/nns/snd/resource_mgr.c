// flags: -O4,p
#include "include/nns_snd.h"

BOOL NNS_SndLockChannel(u32 chBitFlag)
{
    if (chBitFlag == 0)
        return TRUE;
    if (chBitFlag & sSndResource.lockChannel)
        return FALSE;

    SND_LockChannel(chBitFlag, 0);
    sSndResource.lockChannel |= chBitFlag;
    return TRUE;
}

void NNS_SndUnlockChannel(u32 chBitFlag)
{
    if (chBitFlag == 0)
        return;

    SND_UnlockChannel(chBitFlag, 0);
    sSndResource.lockChannel &= ~chBitFlag;
}

#pragma push
#pragma thumb on

BOOL NNSi_SndAllocCapture(u32 captureBitFlag)
{
    if (captureBitFlag & sSndResource.allocCapture)
        return FALSE;
    sSndResource.allocCapture |= captureBitFlag;
    return TRUE;
}
#pragma pop

#pragma push
#pragma thumb on

void NNSi_SndFreeCapture(u32 captureBitFlag)
{
    sSndResource.allocCapture &= ~captureBitFlag;
}
#pragma pop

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

#pragma push
#pragma thumb on

void NNSi_SndFreeAlarm(int alarmNo)
{
    sSndResource.allocAlarm &= ~(1 << alarmNo);
}
#pragma pop

#pragma push
#pragma thumb on

void NNSi_SndInitResourceMgr(void)
{
    sSndResource.lockChannel = 0;
    sSndResource.allocCapture = 0;
    sSndResource.allocAlarm = 0;
}
#pragma pop
