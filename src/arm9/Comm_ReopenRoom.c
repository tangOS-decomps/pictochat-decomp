// decomp: module=unk_autoload_0 addr=0x0232b270 name=Comm_ReopenRoom
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173
#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

void Comm_ClearBusy(void);
void Comm_SetState(int state);
int CommLink_GetMacRank(void);
BOOL CommLink_IsKnownPeer(void *bss);
void CommLink_OnRejoinAlarm(void *arg);
void CommChannels_SetHostFilter(BOOL (*filter)(void *bss));
u8 CommChannels_GetRoom(void);
BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);
void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);

void Comm_ReopenRoom(const CommCallbackArg *arg)
{
    Comm_ClearBusy();
    if (arg->result == 0) {
        Comm_SetState(1);
        if (G_023bd698.unk_14 != 0) {
            int rank = CommLink_GetMacRank();

            CommChannels_SetHostFilter(CommLink_IsKnownPeer);
            Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, rank * 800);
            OS_CancelAlarm(G_023bd728);
            OS_SetAlarm(G_023bd728, OS_MilliSecondsToTicks(5000), CommLink_OnRejoinAlarm, NULL);
        } else {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, 500 + (G_023bd698.randSeed % 200) * 2);
        }
    } else {
        Comm_SetState(12);
    }
}
