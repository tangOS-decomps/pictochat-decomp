// decomp: module=unk_autoload_0 addr=0x02329c14 name=CommChannels_Init
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"


void CommChannels_Init(int count, int capacity)
{
    u8 i;

    G_023bd60c.capacity = capacity;
    G_023bd60c.count = count;
    G_023bd60c.scanChannel = 8;
    G_023bd60c.room = 0;
    if (CommAlloc_023bd5fc == NULL) {
        return;
    }

    G_023bd60c.scanParam = CommAlloc_023bd5fc(0x20, 0x20);
    G_023bd60c.scanBuf = CommAlloc_023bd5fc(sizeof(WMBssDesc), 0x20);
    G_023bd60c.entries = CommAlloc_023bd5fc(G_023bd60c.count * sizeof(CommChannel), 4);
    for (i = 0; i < G_023bd60c.count; i++) {
        CommChannel_Init(&G_023bd60c.entries[i], i, G_023bd60c.capacity);
    }
    OS_CreateAlarm(&G_023bd60c.joinAlarm);
    OS_CreateAlarm(&G_023bd60c.scanAlarm);
}
