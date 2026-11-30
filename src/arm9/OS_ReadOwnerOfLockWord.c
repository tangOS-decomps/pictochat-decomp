#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}
