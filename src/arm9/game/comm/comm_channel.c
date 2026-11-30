// flags: -O4,p
#include "include/comm_channel.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/cache.h"

void CommChannel_Init(CommChannel *channel, int id, int capacity)
{
    u32 size;
    int i;

    channel->id = id;
    channel->hostCount = 0;
    channel->capacity = capacity;
    channel->onHostExpired = NULL;
    if (CommAlloc_023bd5fc != NULL) {
        size = capacity * sizeof(CommHost);
        channel->hosts = (CommHost *)CommAlloc_023bd5fc(size, 0x20);
        channel->alarms = CommAlloc_023bd5fc(capacity * sizeof(OSAlarm), 0x20);
        MIi_CpuClearFast(0, channel->hosts, size);
        DC_StoreRange(channel->hosts, size);
        for (i = 0; i < capacity; i++) {
            OS_CreateAlarm(&channel->alarms[i]);
        }
    }
}

void CommChannel_Release(CommChannel *channel)
{
    channel->hostCount = 0;
    channel->capacity = 0;
    OS_CancelAlarms(channel->id + COMM_ALARM_TAG_BASE);
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(channel->hosts);
        CommFree_023bd5ec(channel->alarms);
    }
}

/* A host alarm ran out: the host stopped beaconing, so free its slot. */
void CommChannel_OnHostExpired(void *arg)
{
    CommHost *host = arg;
    CommChannel *channel = host->channel;

    if (host->length == COMM_HOST_SLOT_USED) {
        channel->hostCount--;
        host->length = 0;
        if (channel->onHostExpired != NULL) {
            channel->onHostExpired(host);
        }
    }
}

int CommChannel_GetHostCount(CommChannel *channel)
{
    return channel->hostCount;
}

/* NULL past the end; note the test lets index == capacity through. */
CommHost *CommChannel_GetHost(CommChannel *channel, u32 index)
{
    if (index > channel->capacity) {
        return NULL;
    }
    return &channel->hosts[index];
}

void CommChannel_CancelAlarms(CommChannel *channel)
{
    OS_CancelAlarms(channel->id + COMM_ALARM_TAG_BASE);
}

void CommChannel_Clear(CommChannel *channel)
{
    u32 size;

    CommChannel_CancelAlarms(channel);
    channel->hostCount = 0;
    size = channel->capacity * sizeof(CommHost);
    MIi_CpuClearFast(0, channel->hosts, size);
    DC_StoreRange(channel->hosts, channel->capacity * sizeof(CommHost));
}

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
