// decomp: module=unk_autoload_0 addr=0x0232b9e4 name=CommPort_Reset
#include "include/comm_ring.h"
#include "include/comm_port.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/wm/wm.h"

void CommPort_Reset(void)
{
    u32 saved = OS_DisableInterrupts();

    G_023bd814.peer = COMM_PEER_NONE;
    G_023bd814.sending = 0;
    G_023bd814.announceState = 0;
    G_023bd814.serial = 0;
    G_023bd814.relayBusy = 0;
    G_023bd814.controlPending = 0;
    CommRing_Clear(&G_023bd854);
    CommRing_Clear(&G_023bd864);
    OS_RestoreInterrupts(saved);
    WM_SetPortCallback(COMM_PORT_CONTROL, CommPort_OnControlRecv, 0);
    WM_SetPortCallback(COMM_PORT_DATA, CommPort_OnDataRecv, 0);
}
