// decomp: module=unk_autoload_0 addr=0x0232b984 name=CommPort_Send
#include "include/comm_state.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

extern const void *G_02369d04;

BOOL CommPort_CanSend(void);
void CommPort_AnnounceSend(void);

BOOL CommPort_Send(const void *data, u32 size)
{
    u32 saved = OS_DisableInterrupts();

    if (CommPort_CanSend()) {
        G_023bd814.sending = 1;
        G_023bd814.sendSize = size;
        G_02369d04 = data;
        G_023bd814.sentSize = 0;
        G_023bd814.lastOffset = -1;
        CommPort_AnnounceSend();
        OS_RestoreInterrupts(saved);
        return TRUE;
    }
    OS_RestoreInterrupts(saved);
    return FALSE;
}

