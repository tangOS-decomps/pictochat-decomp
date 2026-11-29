// decomp: module=arm7 addr=0x022c4bb4 name=OS_ReadOwnerOfLockWord
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

unsigned short OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}
