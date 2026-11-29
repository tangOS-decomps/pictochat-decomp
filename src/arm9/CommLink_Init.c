// decomp: module=unk_autoload_0 addr=0x0232a264 name=CommLink_Init
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

#pragma thumb on

void CommPort_Init(u32 size);
void CommSendQueue_Init(void);
void CommLink_Reset(void);

void CommLink_Init(void)
{
    if (CommAlloc_023bd5fc != NULL) {
        G_023bd698.parentParam = CommAlloc_023bd5fc(0x40, 0x20);
        G_023bd698.gameInfo = CommAlloc_023bd5fc(0x70, 0x20);
        G_023bd698.mpRecvBufSize = 0x1840;
        G_023bd698.mpRecvBuf = CommAlloc_023bd5fc(G_023bd698.mpRecvBufSize, 0x20);
        G_023bd698.mpSendBufSize = 0xe0;
        G_023bd698.mpSendBuf = CommAlloc_023bd5fc(G_023bd698.mpSendBufSize, 0x20);
        G_023bd698.buf_44 = CommAlloc_023bd5fc(0xc0, 0x20);
        G_023bd698.buf_3c = CommAlloc_023bd5fc(0xc0, 0x20);
        CommPort_Init(0x4000);
        CommSendQueue_Init();
    }
    OS_CreateAlarm(&G_023bd728);
    G_023bd698.timerArmed = 0;
    OS_CreateAlarm(&G_023bd6fc);
    G_023bd698.randSeed = OS_GetTick();
    CommLink_Reset();
}
