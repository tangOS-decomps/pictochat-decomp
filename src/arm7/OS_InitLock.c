// decomp: module=arm7 addr=0x022c4948 name=OS_InitLock
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

#define OS_LOCK_ID_ARM9  0x7f
#define OS_LOCK_ID_ARM7  0xbf

extern void FUN_022c49bc(unsigned int count);

void OS_InitLock(void)
{
    static int isInitialized;
    OSLockWord *lockp = (OSLockWord *)0x02fffff0;

    if (isInitialized)
        return;
    isInitialized = 1;

    lockp->extension = 0;
    while (lockp->ownerID != OS_LOCK_ID_ARM9) {
        FUN_022c49bc(0x400);
    }

    ((unsigned int *)0x02ffffb8)[0] = 0xffffffff;
    ((unsigned int *)0x02ffffb8)[1] = 0xffff0000;
    lockp->extension = OS_LOCK_ID_ARM7;
}
