// decomp: module=arm7 addr=0x022c49c8 name=OS_LockByWord
// flags: -O4,s -noThumb

// Spins on OSi_DoTryLockByWord (FIQ left enabled) until the lock is free,
// waiting 0x400 BIOS loops between tries. Returns the last result.

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

extern int OSi_DoTryLockByWord(unsigned short id, OSLockWord *lockp, void (*ctrl)(void), int disableFiq);
extern void FUN_022c49bc(int count);  /* veneer to SVC_WaitByLoop */
int OS_LockByWord(unsigned short id, OSLockWord *lockp, void (*ctrl)(void))
{
    int last;
    while ((last = OSi_DoTryLockByWord(id, lockp, ctrl, 0)) > 0)
        FUN_022c49bc(0x400);
    return last;
}
