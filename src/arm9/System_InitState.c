// decomp: module=unk_autoload_0 addr=0x02322530 name=System_InitState
#include "include/system_state.h"

#pragma thumb on
#pragma optimize_for_size on

extern SystemState G_0238e1dc;

void System_InitState(void)
{
    G_0238e1dc.flags = 0;
    G_0238e1dc.frameCount = 0;
    G_0238e1dc.flags |= 0x200;
    G_0238e1dc.flags |= 0x400;
}
