#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}
