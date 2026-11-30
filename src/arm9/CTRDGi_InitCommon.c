// decomp: module=unk_autoload_0 addr=0x02332788 name=CTRDGi_InitCommon
#include "include/ctrdg_common.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/systemCall.h"
#include "include/ctrdg_pxi.h"
#include "include/nitro/ctrdg/ctrdg.h"

#define SVC_CPUSET_FILL32(words) (0x05000000 | (words))

// Clears the CTRDG work area and takes a lock ID for the Game Pak bus.
void CTRDGi_InitCommon(void)
{
    u32 zero = 0;

    SVC_CpuSet(&zero, &G_023c1310, SVC_CPUSET_FILL32(sizeof(G_023c1310) / 4));
    G_023c130c.lockID = (u16)OS_GetLockID();
}
