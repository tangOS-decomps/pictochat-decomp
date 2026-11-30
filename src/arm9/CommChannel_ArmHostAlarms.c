// decomp: module=unk_autoload_0 addr=0x0232b6d8 name=CommChannel_ArmHostAlarms
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"

#define MS_TO_TICKS(ms)      (((u64)(ms) * 0x82ea) >> 6)

void CommChannel_ArmHostAlarms(CommChannel *channel, u32 timeoutMs)
{
    int i;

    for (i = 0; i < channel->capacity; i++) {
        if (channel->hosts[i].length == COMM_HOST_SLOT_USED) {
            OS_CancelAlarm(&channel->alarms[i]);
            OS_SetAlarm(&channel->alarms[i], MS_TO_TICKS(timeoutMs), CommChannel_OnHostExpired, &channel->hosts[i]);
            OS_SetAlarmTag(&channel->alarms[i], channel->id + COMM_ALARM_TAG_BASE);
        }
    }
}
