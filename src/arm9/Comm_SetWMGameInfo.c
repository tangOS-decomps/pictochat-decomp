// decomp: module=unk_autoload_0 addr=0x0232b064 name=Comm_SetWMGameInfo
#include "include/nitro/wm/wm.h"

extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
extern void Comm_OnGameInfoSet(void);
extern int G_023bd698[];

void Comm_SetWMGameInfo(void)
{
    if (Comm_HasFailed() == 0 &&
        WM_SetGameInfo(Comm_OnGameInfoSet,
                     G_023bd698[0x0D],
                     ((unsigned short *)G_023bd698)[2],
                     0,
                     ((unsigned short *)G_023bd698)[4],
                     1) != 2)
    {
        Comm_SetState(0xC);
    }
}
