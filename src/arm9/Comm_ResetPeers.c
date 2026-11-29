// decomp: module=unk_autoload_0 addr=0x02328e74 name=Comm_ResetPeers
#include "include/comm_queue.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

#pragma thumb on

extern BOOL G_023a0f0c;

void Comm_LeaveRoom(void);
void FUN_02329524(void);

/* Clears the room flag, optionally leaves the room, then wipes the peer table. */
void Comm_ResetPeers(BOOL leave)
{
    G_023a0f0c = FALSE;
    if (leave) {
        Comm_LeaveRoom();
    }
    MIi_CpuClearFast(0, G_023a0f70, sizeof(G_023a0f70));
    DC_StoreRange(G_023a0f70, sizeof(G_023a0f70));
    FUN_02329524();
}

