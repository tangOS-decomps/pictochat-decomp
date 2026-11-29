// decomp: module=unk_autoload_0 addr=0x0232a304 name=CommLink_Release
#include "include/comm_state.h"

#pragma thumb on

void CommSendQueue_Release(void);
void CommPort_Release(void);
void WM_SetPortCallback(int state, int unk_1, int unk_2);

void CommLink_Release(void)
{
    if (CommFree_023bd5ec != NULL) {
        CommSendQueue_Release();
        CommPort_Release();
        CommFree_023bd5ec(G_023bd698.buf_3c);
        CommFree_023bd5ec(G_023bd698.buf_44);
        CommFree_023bd5ec(G_023bd698.buf_28);
        CommFree_023bd5ec(G_023bd698.buf_18);
        CommFree_023bd5ec(G_023bd698.buf_34);
        CommFree_023bd5ec(G_023bd698.parentParam);
    }
    WM_SetPortCallback(12, 0, 0);
}
