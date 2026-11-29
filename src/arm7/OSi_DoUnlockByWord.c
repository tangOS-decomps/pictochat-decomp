// decomp: module=arm7 addr=0x022c4a10 name=OSi_DoUnlockByWord
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

int OSi_DoUnlockByWord(unsigned short lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    unsigned int state;

    if (lockID != lockp->ownerID)
        return -2;

    if (disableFiq)
        state = OS_DisableInterrupts_IrqAndFiq();
    else
        state = OS_DisableInterrupts();

    lockp->ownerID = 0;
    if (ctrlFuncp)
        ctrlFuncp();
    lockp->lockFlag = 0;

    if (disableFiq)
        OS_RestoreInterrupts_IrqAndFiq(state);
    else
        OS_RestoreInterrupts(state);
    return 0;
}
