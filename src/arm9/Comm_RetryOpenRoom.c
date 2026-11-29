// decomp: module=unk_autoload_0 addr=0x0232b320 name=Comm_RetryOpenRoom
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on

#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

void Comm_ClearBusy(void);
void Comm_SetState(int state);
void CommLink_OnRejoinAlarm(void *arg);
u8 CommChannels_GetRoom(void);
BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);

void Comm_RetryOpenRoom(void *arg)
{
    const WMCallback *cb = arg;

    Comm_ClearBusy();
    if (cb->errcode == 0) {
        Comm_SetState(1);
        if (G_023bd698.rejoining != 0) {
            OS_CancelAlarm(&G_023bd728);
            OS_SetAlarm(&G_023bd728, OS_MilliSecondsToTicks(5000), CommLink_OnRejoinAlarm, NULL);
        }
        Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, 4000);
    } else {
        Comm_SetState(12);
    }
}
