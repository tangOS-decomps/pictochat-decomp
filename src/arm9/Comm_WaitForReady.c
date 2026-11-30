// decomp: module=unk_autoload_0 addr=0x023298d8 name=Comm_WaitForReady
#include "include/comm_state.h"
#include "include/nitro/os/tick.h"

#define COMM_WAIT_TIMEOUT_MS 2000
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void Comm_WaitForReady(BOOL stateZeroEndsWait)
{
    u64 start = OS_GetTick();

    while (Comm_GetState() != 1 && (!stateZeroEndsWait || Comm_GetState() != 0)) {
        if (Comm_GetState() == COMM_STATE_ENDED) {
            return;
        }
        if (!stateZeroEndsWait && Comm_GetState() == 0) {
            Comm_SetState(COMM_STATE_ENDED);
            return;
        }
        if (((OS_GetTick() - start) << 6) / TICKS_PER_64MS > COMM_WAIT_TIMEOUT_MS || Comm_GetState() >= COMM_STATE_FAILED) {
            G_023bd5e0.busy = 0;
            Comm_RequestReset();
            Comm_SetState(2);
            start = OS_GetTick();
        }
    }
}
