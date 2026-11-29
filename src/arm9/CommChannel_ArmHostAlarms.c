// decomp: module=unk_autoload_0 addr=0x0232b6d8 name=CommChannel_ArmHostAlarms
#include "include/comm_state.h"

#pragma thumb on

#define COMM_HOST_SLOT_USED  1
#define COMM_ALARM_TAG_BASE  0x80
#define MS_TO_TICKS(ms)      (((u64)(ms) * 0x82ea) >> 6)

void FUN_02331ef0(void *alarm);
void FUN_02331ea8(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);
void FUN_02331ff8(void *alarm, u32 tag);
void FUN_0232b66c(void *arg);

void CommChannel_ArmHostAlarms(CommChannel *channel, u32 timeoutMs)
{
    int i;

    for (i = 0; i < channel->capacity; i++) {
        if (channel->hosts[i].length == COMM_HOST_SLOT_USED) {
            FUN_02331ef0(channel->alarms + i * COMM_ALARM_SIZE);
            FUN_02331ea8(channel->alarms + i * COMM_ALARM_SIZE, MS_TO_TICKS(timeoutMs), FUN_0232b66c, &channel->hosts[i]);
            FUN_02331ff8(channel->alarms + i * COMM_ALARM_SIZE, channel->id + COMM_ALARM_TAG_BASE);
        }
    }
}
