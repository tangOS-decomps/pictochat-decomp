// decomp: module=unk_autoload_0 addr=0x02329db8 name=Comm_OpenRoom
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16

void Comm_WaitForReady(int unk);
void Comm_SelectChannel(int room);
void Comm_SetState(int state);
void CommChannel_Clear(u8 *entry);
void CommChannel_ArmHostAlarms(u8 *entry, int timeout);
void CommChannels_SetHostFilter(int unk);
void Comm_StartWMScan(void);

BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c)
{
    Comm_WaitForReady(0);
    if (Comm_GetState() == 1) {
        Comm_SelectChannel(room);
        Comm_SetState(3);
        if (unk_1c != 0) {
            CommChannel_Clear(G_023bd60c.entries + G_023bd60c.room * CHANNEL_ENTRY_SIZE);
        } else {
            CommChannel_ArmHostAlarms(G_023bd60c.entries + G_023bd60c.room * CHANNEL_ENTRY_SIZE, 500);
            CommChannels_SetHostFilter(0);
        }
        G_023bd60c.phase = 0;
        G_023bd60c.unk_1c = unk_1c;
        G_023bd60c.unk_14 = 0;
        OS_CancelAlarm(G_023bd60c.joinAlarm);
        G_023bd60c.unk_10 = 0;
        G_023bd60c.unk_8 = unk_8;
        G_023bd60c.unk_28 = 1;
        G_023bd60c.unk_2c = unk_2c;
        Comm_StartWMScan();
    }
    return TRUE;
}
