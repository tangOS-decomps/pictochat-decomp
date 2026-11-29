//cpp
// decomp: module=unk_autoload_0 addr=0x02337e88 name=SNDi_CallAlarmHandler
// The low byte is the alarm number, the next byte the id it was armed with;
// a stale id means the alarm was re-armed or stopped since.

#include "include/snd_command.h"

#pragma thumb on

extern "C" {

void SNDi_CallAlarmHandler(int alarmNo)
{
    u8 index = (u8)alarmNo;
    u8 id = (u8)(alarmNo >> 8);
    SNDAlarm *alarm = &G_023c3440[index];

    if (id != alarm->id) {
        return;
    }
    if (alarm->func == NULL) {
        return;
    }
    alarm->func(alarm->arg);
}

}
