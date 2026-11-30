// decomp: module=unk_autoload_0 addr=0x0232b0d0 name=Comm_StartWMMP
#include "include/comm_port.h"
#include "include/comm_send_queue.h"
#include "include/nitro/wm/wm.h"

void Comm_StartWMMP(void)
{
    if (Comm_HasFailed() == 0)
    {
        CommPort_Reset();
        CommSendQueue_Clear();

        G_023bd698.keepAliveBusy = 0;
        G_023bd698.peerTableBusy = 0;
        G_023bd698.peerTablePending = 0;

        if (WM_StartMPEx(Comm_OnDataEvent,
                         G_023bd698.mpRecvBuf,
                         G_023bd698.mpRecvBufSize,
                         G_023bd698.mpSendBuf,
                         G_023bd698.mpSendBufSize,
                         4, 4, 1, 1, 1, 0) != 2)
        {
            Comm_SetState(COMM_STATE_FAILED);
        }
    }
}
