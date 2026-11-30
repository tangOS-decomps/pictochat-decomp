// decomp: module=unk_autoload_0 addr=0x02329228 name=Comm_CanSend
#include "include/game_common.h"
#include "include/comm_port.h"

#pragma optimize_for_size on

BOOL Comm_CanSend(void)
{
    if (Comm_GetState() == 6 || Comm_GetState() == 7) {
        return CommPort_CanSend();
    }
    if (Comm_GetState() == 3 || Comm_GetState() == 4 || Comm_GetState() == 5 ||
        Comm_GetState() == 8 || Comm_GetState() == 2) {
        return TRUE;
    }
    return FALSE;
}
