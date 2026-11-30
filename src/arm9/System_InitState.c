#include "include/system_state.h"

#pragma thumb on
#pragma optimize_for_size on

void System_InitState(void)
{
    G_0238e1dc.flags = 0;
    G_0238e1dc.frameCount = 0;
    G_0238e1dc.flags |= 0x200;
    G_0238e1dc.flags |= 0x400;
}
