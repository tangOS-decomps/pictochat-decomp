//cpp
// decomp: module=unk_autoload_0 addr=0x0232b95c name=CommPort_CanSend
#include "include/comm_state.h"

#pragma thumb on

extern "C" {

int Comm_GetState(void);

BOOL CommPort_CanSend(void)
{
    if ((Comm_GetState() == 6 || Comm_GetState() == 7) && G_023bd814.sending == 0) {
        return TRUE;
    }
    return FALSE;
}

}
