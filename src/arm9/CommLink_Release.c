// decomp: module=unk_autoload_0 addr=0x0232a304 name=CommLink_Release
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

void CommSendQueue_Release(void);
void CommPort_Release(void);

void CommLink_Release(void)
{
    if (CommFree_023bd5ec != NULL) {
        CommSendQueue_Release();
        CommPort_Release();
        CommFree_023bd5ec(G_023bd698.buf_3c);
        CommFree_023bd5ec(G_023bd698.buf_44);
        CommFree_023bd5ec(G_023bd698.mpSendBuf);
        CommFree_023bd5ec(G_023bd698.mpRecvBuf);
        CommFree_023bd5ec(G_023bd698.gameInfo);
        CommFree_023bd5ec(G_023bd698.parentParam);
    }
    WM_SetPortCallback(12, 0, 0);
}
