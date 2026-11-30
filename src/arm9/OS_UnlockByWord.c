// decomp: module=unk_autoload_0 addr=0x0233098c name=OS_UnlockByWord
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void))
{
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}
