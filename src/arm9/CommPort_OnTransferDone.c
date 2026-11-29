// decomp: module=unk_autoload_0 addr=0x0232bac4 name=CommPort_OnTransferDone
#include "include/comm_state.h"

#pragma thumb on

u16 FUN_0232a4e8(void);
void FUN_0232bd8c(void);

void CommPort_OnTransferDone(void *unused, const CommPortMsg *msg)
{
    if (G_023bd814.unk_2c != 0) {
        G_023bd814.unk_38 = 3;
    } else {
        G_023bd814.unk_38 = 0;
    }
    G_023bd814.unk_20 = -1;
    if (G_023bd814.onReceive != NULL && msg->unk_c != 0) {
        G_023bd814.onReceive(G_023bd814.unk_0, G_023bd814.buf_30, G_023bd814.unk_18);
    }
    if (FUN_0232a4e8() == 0 && G_023bd814.sending == 2) {
        G_023bd814.sending = 0;
        G_023bd814.unk_0 = 0xffff;
    }
    FUN_0232bd8c();
}
