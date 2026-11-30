#include "include/comm_channel.h"
#include "include/nitro/os/interrupt.h"

void CommChannels_SetHostFilter(CommHostFilter filter)
{
    int saved = OS_DisableInterrupts();

    G_023bd60c.hostFilter = filter;
    OS_RestoreInterrupts(saved);
}
