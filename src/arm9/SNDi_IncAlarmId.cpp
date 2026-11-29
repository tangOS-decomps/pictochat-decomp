//cpp
// decomp: module=unk_autoload_0 addr=0x02337e54 name=SNDi_IncAlarmId
// Bumping the id makes any notification already in flight for this alarm stale.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

void SNDi_IncAlarmId(int alarmNo)
{
    SNDAlarm *alarm = &G_023c3440[alarmNo];

    alarm->id++;
}

}
