//cpp
// decomp: module=unk_autoload_0 addr=0x0232b9e4 name=CommPort_Reset
#include "include/comm_state.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

void CommRing_Clear(CommRing *ring);
void WM_SetPortCallback(int port, void (*callback)(void), int unk);
void CommPort_OnControlRecv(void);
void CommPort_OnDataRecv(void);

void CommPort_Reset(void)
{
    u32 saved = IRQ::Disable();

    G_023bd814.peer = 0xffff;
    G_023bd814.sending = 0;
    G_023bd814.unk_38 = 0;
    G_023bd814.unk_4 = 0;
    G_023bd814.unk_24 = 0;
    G_023bd814.unk_2c = 0;
    CommRing_Clear(&G_023bd854);
    CommRing_Clear(&G_023bd864);
    IRQ::Restore(saved);
    WM_SetPortCallback(13, CommPort_OnControlRecv, 0);
    WM_SetPortCallback(14, CommPort_OnDataRecv, 0);
}

}
