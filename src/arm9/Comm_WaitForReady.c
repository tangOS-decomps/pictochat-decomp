// decomp: module=unk_autoload_0 addr=0x023298d8 name=Comm_WaitForReady
#include "include/comm_state.h"

#pragma thumb on

#define COMM_WAIT_TIMEOUT_MS 2000
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

u64 FUN_02331ca8(void);
void FUN_02329bd8(int state);
void FUN_023298c0(void);

void Comm_WaitForReady(BOOL stateZeroEndsWait)
{
    u64 start = FUN_02331ca8();

    while (FUN_0232996c() != 1 && (!stateZeroEndsWait || FUN_0232996c() != 0)) {
        if (FUN_0232996c() == 14) {
            return;
        }
        if (!stateZeroEndsWait && FUN_0232996c() == 0) {
            FUN_02329bd8(14);
            return;
        }
        if (((FUN_02331ca8() - start) << 6) / TICKS_PER_64MS > COMM_WAIT_TIMEOUT_MS || FUN_0232996c() >= 12) {
            G_023bd5e0.unk_10 = 0;
            FUN_023298c0();
            FUN_02329bd8(2);
            start = FUN_02331ca8();
        }
    }
}
