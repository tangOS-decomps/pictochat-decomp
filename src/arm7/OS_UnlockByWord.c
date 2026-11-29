// decomp: module=arm7 addr=0x022c4a8c name=OS_UnlockByWord
// flags: -O4,s -noThumb

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

extern int FUN_037fc4a0(unsigned short id, OSLockWord *lockp, void (*ctrl)(void), int disableFiq);
int OS_UnlockByWord(unsigned short id, OSLockWord *lockp, void (*ctrl)(void))
{
    return FUN_037fc4a0(id, lockp, ctrl, 0);
}
