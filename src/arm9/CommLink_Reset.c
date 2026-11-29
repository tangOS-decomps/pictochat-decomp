// decomp: module=unk_autoload_0 addr=0x0232a1e4 name=CommLink_Reset
#include "include/comm_state.h"

#pragma thumb on

void FUN_023374f0(void *dest, u8 value, u32 size);
void CommPort_Reset(void);
void CommSendQueue_Clear(void);

void CommLink_Reset(void)
{
    CommMacAddr zero;
    CommMacAddr none;
    int i;

    G_023bd698.aid = 0xffff;
    G_023bd698.unk_38 = 0;
    G_023bd698.leaveRequested = 0;
    G_023bd698.leaving = 0;
    G_023bd698.unk_2c = 0;
    G_023bd698.unk_48 = 0;
    G_023bd698.unk_14 = 0;
    G_023bd698.unk_1c = 0;
    G_023bd698.unk_10 = 0;
    G_023bd698.unk_20 = 0;
    G_023bd698.unk_24 = 0;
    G_023bd698.unk_0 = 8;
    G_023bd698.tickLo = 0;
    G_023bd698.tickHi = 0;
    G_023bd698.unk_58 = 0;
    FUN_023374f0(&zero, 0, sizeof(zero));
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        none = zero;
        G_023bd7b4[i] = none;
        G_023bd754[i] = none;
    }
    CommPort_Reset();
    CommSendQueue_Clear();
}
