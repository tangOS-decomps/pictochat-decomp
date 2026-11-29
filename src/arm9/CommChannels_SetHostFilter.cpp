//cpp
// decomp: module=unk_autoload_0 addr=0x02329d0c name=CommChannels_SetHostFilter
#include "include/comm_state.h"

#pragma thumb on

extern "C" {

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int saved);

void CommChannels_SetHostFilter(BOOL (*filter)(void *bss))
{
    int saved = OS_DisableInterrupts();

    G_023bd60c.hostFilter = filter;
    OS_RestoreInterrupts(saved);
}

}
