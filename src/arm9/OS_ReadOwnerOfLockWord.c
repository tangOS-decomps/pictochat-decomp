// decomp: module=unk_autoload_0 addr=0x02330aa0 name=OS_ReadOwnerOfLockWord
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}
