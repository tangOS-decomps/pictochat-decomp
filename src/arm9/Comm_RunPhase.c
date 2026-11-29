// decomp: module=unk_autoload_0 addr=0x02329e4c name=Comm_RunPhase
#include "include/comm_state.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16

void Comm_StartWMScan(void);
void FUN_0232b6a4(u8 *entry);
void Comm_EndWMScan(void);

BOOL Comm_RunPhase(void)
{
    if (G_023bd60c.phase == 0) {
        Comm_StartWMScan();
        return TRUE;
    }
    if (G_023bd60c.phase == 1) {
        FUN_0232b6a4(G_023bd60c.entries + G_023bd60c.room * CHANNEL_ENTRY_SIZE);
        Comm_EndWMScan();
        return TRUE;
    }
    return FALSE;
}
