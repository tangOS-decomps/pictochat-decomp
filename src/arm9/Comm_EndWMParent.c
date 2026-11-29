// decomp: module=unk_autoload_0 addr=0x0232ae88 name=Comm_EndWMParent
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern void Comm_SetState(int);
void Comm_EndWMParent(void)
{
    if (WM_EndParent(Comm_OnLinkClosed) != 2) Comm_SetState(0xc);
}
