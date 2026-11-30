#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

void Comm_SetWMGameInfo(void)
{
    if (Comm_HasFailed() == 0 &&
        WM_SetGameInfo(Comm_OnGameInfoSet,
                     G_023bd698.gameInfo,
                     G_023bd698.gameInfoLength,
                     0,
                     G_023bd698.tgid,
                     1) != 2)
    {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
