// decomp: module=unk_autoload_0 addr=0x0232a428 name=Comm_LeaveRoom
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

int Comm_GetState(void);
void CommChannels_SetHostFilter(int unk);
void Comm_ScheduleReset(void);
void Comm_WaitForReady(int unk);

void Comm_LeaveRoom(void)
{
    u32 saved = OS_DisableInterrupts();

    G_023bd698.unk_14 = 0;
    OS_CancelAlarm(G_023bd728);
    CommChannels_SetHostFilter(0);
    if (Comm_GetState() == 7) {
        G_023bd698.leaveRequested = 1;
        G_023bd698.unk_2c = 0;
    } else if (Comm_GetState() != 0 && Comm_GetState() != 1) {
        Comm_ScheduleReset();
    }
    OS_RestoreInterrupts(saved);
    Comm_WaitForReady(0);
}

