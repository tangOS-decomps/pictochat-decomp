// decomp: module=unk_autoload_0 addr=0x0232b1c0 name=Comm_EndWMMP
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
extern void Comm_OnDataSharingEnded(void);
void Comm_EndWMMP(void)
{
    if (Comm_HasFailed() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(0xc);
}
