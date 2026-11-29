// decomp: module=unk_autoload_0 addr=0x02329c14 name=CommChannels_Init
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16

void CommChannel_Init(u8 *entry, int index, int unk);

void CommChannels_Init(int count, int unk)
{
    u8 i;

    G_023bd60c.unk_1 = unk;
    G_023bd60c.count = count;
    G_023bd60c.unk_4 = 8;
    G_023bd60c.room = 0;
    if (CommAlloc_023bd5fc == NULL) {
        return;
    }

    G_023bd60c.scanParam = CommAlloc_023bd5fc(0x20, 0x20);
    G_023bd60c.scanBuf = CommAlloc_023bd5fc(0xc0, 0x20);
    G_023bd60c.entries = CommAlloc_023bd5fc(G_023bd60c.count * CHANNEL_ENTRY_SIZE, 4);
    for (i = 0; i < G_023bd60c.count; i++) {
        CommChannel_Init(G_023bd60c.entries + i * CHANNEL_ENTRY_SIZE, i, G_023bd60c.unk_1);
    }
    OS_CreateAlarm(&G_023bd60c.joinAlarm);
    OS_CreateAlarm(&G_023bd60c.scanAlarm);
}
