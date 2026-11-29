// decomp: module=unk_autoload_0 addr=0x0232aea0 name=Comm_OnLinkClosed
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

void Comm_ClearBusy(void);
BOOL Comm_HandleRequest(void);
void Comm_SetState(int state);
u8 CommChannels_GetRoom(void);
BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);
void CommLink_Reset(void);

void Comm_OnLinkClosed(void *arg)
{
    const WMCallback *cb = arg;
    int room;

    if (cb->apiid == WM_APIID_RESET) {
        Comm_ClearBusy();
    }
    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        Comm_SetState(1);
        G_023bd698.aid = 0xffff;
        G_023bd698.leaveRequested = 0;
        G_023bd698.leaving = 0;
        if (G_023bd698.unk_2c != 0) {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            room = CommChannels_GetRoom();
            Comm_OpenRoom(room, TRUE, TRUE, 500 + (G_023bd698.randSeed % 200) * 2);
        } else {
            CommLink_Reset();
        }
    } else {
        Comm_SetState(12);
    }
}
