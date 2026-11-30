// decomp: module=unk_autoload_0 addr=0x0233088c name=OS_InitLock
#include "include/os_spinlock.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/systemCall.h"

extern int G_023c07c0;
#define sLockInitialized G_023c07c0

void OS_InitLock(void)
{
    OSLockWord *lockp = (OSLockWord *)HW_INIT_LOCK_BUF;

    if (sLockInitialized)
        return;
    sLockInitialized = 1;

    // Take the init lock with the ID just below ours and wait for the ARM7
    // to finish its side.
    lockp->lockFlag = 0;
    (void)OS_LockByWord(OS_MAINP_LOCK_ID - 1, lockp, NULL);
    while (lockp->extension != 0) {
        SVC_WaitByLoop(0x400);
    }

    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[0] = 0xffffffff;
    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[1] = 0xffff0000;
    MIi_CpuClear32(0, (void *)HW_SHARED_LOCK_BUF, HW_CTRDG_LOCK_BUF - HW_SHARED_LOCK_BUF);

    // Hand the card and cartridge buses to the ARM7.
    reg_MI_EXMEMCNT |= REG_MI_EXMEMCNT_CP_MASK;
    reg_MI_EXMEMCNT |= REG_MI_EXMEMCNT_MP_MASK;

    (void)OS_UnlockByWord(OS_MAINP_LOCK_ID - 1, lockp, NULL);
    (void)OS_LockByWord(OS_MAINP_LOCK_ID, lockp, NULL);
}
