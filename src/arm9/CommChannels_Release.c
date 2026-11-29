// decomp: module=unk_autoload_0 addr=0x02329c94 name=CommChannels_Release
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16

void CommChannel_Release(u8 *entry);

void CommChannels_Release(void)
{
    u8 i;

    if (CommFree_023bd5ec != NULL) {
        for (i = 0; i < G_023bd60c.count; i++) {
            CommChannel_Release(G_023bd60c.entries + i * CHANNEL_ENTRY_SIZE);
        }
        CommFree_023bd5ec(G_023bd60c.entries);
        CommFree_023bd5ec(G_023bd60c.scanParam);
        CommFree_023bd5ec(G_023bd60c.scanBuf);
    }
    G_023bd60c.hostFilter = NULL;
    G_023bd60c.unk_1c = 0;
    G_023bd60c.unk_14 = 0;
    OS_CancelAlarm(&G_023bd60c.joinAlarm);
    G_023bd60c.unk_8 = 0;
    G_023bd60c.scanAlarmPending = 0;
    OS_CancelAlarm(&G_023bd60c.scanAlarm);
}
