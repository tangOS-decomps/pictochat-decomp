// decomp: module=arm7 addr=0x022c4a9c name=OSi_DoTryLockByWord
// flags: -O4,s -noThumb
typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

extern unsigned int OS_DisableInterrupts(void);
extern unsigned int OS_RestoreInterrupts(unsigned int state);
extern unsigned int OS_DisableInterrupts_IrqAndFiq(void);
extern unsigned int OS_RestoreInterrupts_IrqAndFiq(unsigned int state);
extern int MI_SwapWord(unsigned int value, volatile unsigned int *addr);

int OSi_DoTryLockByWord(unsigned short lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), int disableFiq)
{
    unsigned int state;
    int lastLockFlag;

    if (disableFiq)
        state = OS_DisableInterrupts_IrqAndFiq();
    else
        state = OS_DisableInterrupts();

    lastLockFlag = MI_SwapWord(lockID, &lockp->lockFlag);
    if (!lastLockFlag) {
        if (ctrlFuncp)
            ctrlFuncp();
        lockp->ownerID = lockID;
    }

    if (disableFiq)
        OS_RestoreInterrupts_IrqAndFiq(state);
    else
        OS_RestoreInterrupts(state);
    return lastLockFlag;
}
