// decomp: module=arm7 addr=0x022c4bb4 name=OS_ReadOwnerOfLockWord
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}
