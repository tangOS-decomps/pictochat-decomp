// decomp: module=unk_autoload_0 addr=0x0232b9cc name=CommPort_SetReceiveCallback
#include "include/comm_port.h"
#include "include/nitro/os/interrupt.h"

void CommPort_SetReceiveCallback(CommPortRecvFunc callback)
{
    int saved = OS_DisableInterrupts();

    G_023bd814.onReceive = callback;
    OS_RestoreInterrupts(saved);
}
