//cpp
// decomp: module=unk_autoload_0 addr=0x0232b984 name=CommPort_Send
#include "include/comm_state.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

extern const void *G_02369d04;

BOOL CommPort_CanSend(void);
void CommPort_AnnounceSend(void);

BOOL CommPort_Send(const void *data, u32 size)
{
    u32 saved = IRQ::Disable();

    if (CommPort_CanSend()) {
        G_023bd814.sending = 1;
        G_023bd814.sendSize = size;
        G_02369d04 = data;
        G_023bd814.unk_1c = 0;
        G_023bd814.unk_20 = -1;
        CommPort_AnnounceSend();
        IRQ::Restore(saved);
        return TRUE;
    }
    IRQ::Restore(saved);
    return FALSE;
}

}
