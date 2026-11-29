// decomp: module=unk_autoload_0 addr=0x02329978 name=Comm_GetStatusBuffer
#include "include/comm_state.h"
#include "include/nitro/os/cache.h"

#pragma thumb on
#pragma optimize_for_size on

#define COMM_STATUS_SIZE 0x7d0

/* The WM status block the ARM7 keeps up to date, freshly read from memory. */
WMStatus *Comm_GetStatusBuffer(void)
{
    DC_InvalidateRange(G_023bd5e0.work->status, COMM_STATUS_SIZE);
    return G_023bd5e0.work->status;
}
