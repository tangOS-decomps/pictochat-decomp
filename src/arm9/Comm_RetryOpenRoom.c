// decomp: module=unk_autoload_0 addr=0x0232b320 name=Comm_RetryOpenRoom
#include "include/comm_state.h"

#pragma thumb on

#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

void Comm_ClearBusy(void);
void Comm_SetState(int state);
void CommLink_OnRejoinAlarm(void *arg);
u8 CommChannels_GetRoom(void);
BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);
void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);

void Comm_RetryOpenRoom(const CommCallbackArg *arg)
{
    Comm_ClearBusy();
    if (arg->result == 0) {
        Comm_SetState(1);
        if (G_023bd698.unk_14 != 0) {
            OS_CancelAlarm(G_023bd728);
            OS_SetAlarm(G_023bd728, OS_MilliSecondsToTicks(5000), CommLink_OnRejoinAlarm, NULL);
        }
        Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, 4000);
    } else {
        Comm_SetState(12);
    }
}
