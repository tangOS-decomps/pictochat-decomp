// Bumping the id makes any notification already in flight for this alarm stale.

#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on

void SNDi_IncAlarmId(int alarmNo)
{
    SNDiAlarmCallbackInfo *alarm = &G_023c3440[alarmNo];

    alarm->id++;
}

