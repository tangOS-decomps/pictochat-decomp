// decomp: module=unk_autoload_0 addr=0x0232ad80 name=CommLink_CheckLeaving
#include "include/comm_state.h"

#pragma thumb on

void Comm_EndWMMP(void);

BOOL CommLink_CheckLeaving(void)
{
    if (G_023bd698.leaving != 0) {
        return TRUE;
    }
    if (G_023bd698.leaveRequested != 0) {
        G_023bd698.leaving = 1;
        Comm_EndWMMP();
        return TRUE;
    }
    return FALSE;
}
