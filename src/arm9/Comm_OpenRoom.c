// decomp: module=unk_autoload_0 addr=0x02329db8 name=Comm_OpenRoom
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"


BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c)
{
    Comm_WaitForReady(0);
    if (Comm_GetState() == 1) {
        Comm_SelectChannel(room);
        Comm_SetState(3);
        if (unk_1c != 0) {
            CommChannel_Clear(&G_023bd60c.entries[G_023bd60c.room]);
        } else {
            CommChannel_ArmHostAlarms(&G_023bd60c.entries[G_023bd60c.room], 500);
            CommChannels_SetHostFilter(NULL);
        }
        G_023bd60c.phase = 0;
        G_023bd60c.unk_1c = unk_1c;
        G_023bd60c.unk_14 = 0;
        OS_CancelAlarm(&G_023bd60c.joinAlarm);
        G_023bd60c.joinWaitEnded = 0;
        G_023bd60c.unk_8 = unk_8;
        G_023bd60c.scanAlarmPending = 1;
        G_023bd60c.scanAlarmMs = unk_2c;
        Comm_StartWMScan();
    }
    return TRUE;
}
