//cpp
// decomp: module=unk_autoload_0 addr=0x0232b380 name=CommChannel_Init
#include "include/comm_state.h"

#pragma thumb on

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {

void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void OS_CreateAlarm(void *alarm);

void CommChannel_Init(CommChannel *channel, int id, int capacity)
{
    u32 size;
    int i;

    channel->id = id;
    channel->hostCount = 0;
    channel->capacity = capacity;
    channel->unk_c = 0;
    if (CommAlloc_023bd5fc != NULL) {
        size = capacity * sizeof(CommHost);
        channel->hosts = (CommHost *)CommAlloc_023bd5fc(size, 0x20);
        channel->alarms = (u8 *)CommAlloc_023bd5fc(capacity * COMM_ALARM_SIZE, 0x20);
        MIi_CpuClearFast(0, channel->hosts, size);
        CP15::FlushDataCache((u32)channel->hosts, size);
        for (i = 0; i < capacity; i++) {
            OS_CreateAlarm(channel->alarms + i * COMM_ALARM_SIZE);
        }
    }
}

}
