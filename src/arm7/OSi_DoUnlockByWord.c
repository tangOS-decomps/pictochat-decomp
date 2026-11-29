// decomp: module=arm7 addr=0x022c4a10 name=OSi_DoUnlockByWord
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
