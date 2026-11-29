// decomp: module=unk_autoload_0 addr=0x0232a368 name=Comm_EnterRoom
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

void Comm_WaitForReady(int unk);
void Comm_SelectChannel(int room);
void CommPort_Reset(void);
void CommSendQueue_Clear(void);
void CommLink_ClearPeerTable(void);
BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);
void Comm_JoinHost(CommHost *host, int unk);

BOOL Comm_EnterRoom(int room, CommHost *host)
{
    G_023bd698.rejoining = 0;
    OS_CancelAlarm(&G_023bd728);
    CommChannels_SetHostFilter(NULL);
    G_023bd698.timerArmed = 0;
    OS_CancelAlarm(&G_023bd6fc);
    G_023bd698.leaveRequested = 0;
    G_023bd698.leaving = 0;
    Comm_WaitForReady(0);
    if (Comm_GetState() == 1) {
        G_023bd698.randSeed = OS_GetTick();
        WM_SetPortCallback(12, Comm_OnLinkEvent, 0);
        Comm_SelectChannel(room);
        CommPort_Reset();
        CommSendQueue_Clear();
        G_023bd698.keepAliveBusy = 0;
        G_023bd698.peerTableBusy = 0;
        G_023bd698.peerTablePending = 0;
        CommLink_ClearPeerTable();
        if (host == NULL) {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            return Comm_OpenRoom(room, TRUE, TRUE, 500 + (G_023bd698.randSeed % 200) * 2);
        }
        Comm_JoinHost(host, 0);
        return TRUE;
    }
    return FALSE;
}
