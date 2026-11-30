#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

// Old spelling of OS_UnlockByWord, kept by the SDK for compatibility.
s32 OS_UnLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}
