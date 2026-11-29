// decomp: module=unk_autoload_0 addr=0x02329d0c name=CommChannels_SetHostFilter
#include "include/comm_state.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

void CommChannels_SetHostFilter(BOOL (*filter)(void *bss))
{
    int saved = OS_DisableInterrupts();

    G_023bd60c.hostFilter = filter;
    OS_RestoreInterrupts(saved);
}

