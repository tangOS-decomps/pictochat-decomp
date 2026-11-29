// decomp: module=unk_autoload_0 addr=0x0232aadc name=CommLink_ArmTimer
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173
#define LINK_ALARM_TICKS 0x7fd88

u64 FUN_02331ca8(void);
void FUN_02331ea8(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);
void FUN_0232aa8c(void *arg);

void CommLink_ArmTimer(void)
{
    u64 now = FUN_02331ca8();

    G_023bd698.tickLo = now;
    G_023bd698.tickHi = now >> 32;
    G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    G_023bd698.unk_58 = 1200 + (G_023bd698.randSeed % 200) * 5;
    G_023bd698.unk_1c = 0;
    if (G_023bd698.unk_54 == 0) {
        G_023bd698.unk_54 = 1;
        FUN_02331ea8(G_023bd6fc, LINK_ALARM_TICKS, FUN_0232aa8c, NULL);
    }
}
