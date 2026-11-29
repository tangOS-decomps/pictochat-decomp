// decomp: module=unk_autoload_0 addr=0x0232b6d8 name=CommChannel_ArmHostAlarms
#include "include/comm_state.h"

#pragma thumb on

#define COMM_HOST_SLOT_USED  1
#define COMM_ALARM_TAG_BASE  0x80
#define MS_TO_TICKS(ms)      (((u64)(ms) * 0x82ea) >> 6)

void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);
void OS_SetAlarmTag(void *alarm, u32 tag);
void CommChannel_OnHostExpired(void *arg);

void CommChannel_ArmHostAlarms(CommChannel *channel, u32 timeoutMs)
{
    int i;

    for (i = 0; i < channel->capacity; i++) {
        if (channel->hosts[i].length == COMM_HOST_SLOT_USED) {
            OS_CancelAlarm(channel->alarms + i * COMM_ALARM_SIZE);
            OS_SetAlarm(channel->alarms + i * COMM_ALARM_SIZE, MS_TO_TICKS(timeoutMs), CommChannel_OnHostExpired, &channel->hosts[i]);
            OS_SetAlarmTag(channel->alarms + i * COMM_ALARM_SIZE, channel->id + COMM_ALARM_TAG_BASE);
        }
    }
}
