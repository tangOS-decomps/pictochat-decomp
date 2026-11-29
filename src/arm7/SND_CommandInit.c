// decomp: module=arm7 addr=0x022c9c18 name=SND_CommandInit
#include "include/nitro/pxi/fifo.h"
#include "include/os_message.h"
#include "include/snd_seq_player_arm7.h"

void FUN_022c7c8c(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount);  // veneer to OS_InitMessageQueue
extern OSMessageQueue G_038069bc;       // sMsgQ
extern OSMessage G_038069dc[8];         // its messages
extern void G_03801b39(int tag, u32 data, BOOL err);   // PxiFifoCallback (Thumb)

void SND_CommandInit(void)
{
    FUN_022c7c8c(&G_038069bc, G_038069dc, 8);
    PXI_SetFifoRecvCallback(7, G_03801b39);
    G_03805838 = NULL;
}
