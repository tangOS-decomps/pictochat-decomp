// decomp: module=unk_autoload_0 addr=0x02331554 name=OS_Init
#include "include/nitro/card/card.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/exception.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/ownerInfo.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/os/valarm.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"

// Start-up of the OS layer, in dependency order. The FUN_ calls are other
// SDK init routines not matched yet.
void OS_Init(void)
{
    PXI_Init();
    OS_InitArena();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitResourceOwners();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_WaitVCount0();
}
