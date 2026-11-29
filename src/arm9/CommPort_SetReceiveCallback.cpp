//cpp
// decomp: module=unk_autoload_0 addr=0x0232b9cc name=CommPort_SetReceiveCallback
#include "include/comm_state.h"

#pragma thumb on

extern "C" {

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int saved);

void CommPort_SetReceiveCallback(void (*callback)(u16 sender, void *data, u32 size))
{
    int saved = OS_DisableInterrupts();

    G_023bd814.onReceive = callback;
    OS_RestoreInterrupts(saved);
}

}
