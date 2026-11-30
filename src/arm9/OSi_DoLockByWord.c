// decomp: module=unk_autoload_0 addr=0x0233090c name=OSi_DoLockByWord
#include "include/os_spinlock.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/os/spinlock.h"

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    s32 lastLockFlag;

    while ((lastLockFlag = OSi_DoTryLockForWord(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        SVC_WaitByLoop(0x400);
    }
    return lastLockFlag;
}
