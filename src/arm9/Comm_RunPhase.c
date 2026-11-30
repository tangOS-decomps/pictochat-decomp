// decomp: module=unk_autoload_0 addr=0x02329e4c name=Comm_RunPhase
#include "include/comm_channel.h"

void Comm_EndWMScan(void);

BOOL Comm_RunPhase(void)
{
    if (G_023bd60c.phase == 0) {
        Comm_StartWMScan();
        return TRUE;
    }
    if (G_023bd60c.phase == 1) {
        CommChannel_CancelAlarms(&G_023bd60c.entries[G_023bd60c.room]);
        Comm_EndWMScan();
        return TRUE;
    }
    return FALSE;
}
