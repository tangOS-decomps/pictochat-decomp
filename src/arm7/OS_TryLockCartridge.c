// decomp: module=arm7 addr=0x022c4b8c name=OS_TryLockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Tries once to take the cartridge lock word (0x02ffffe8) with FIQ disabled.

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

extern int FUN_037fc52c(unsigned short id, OSLockWord *lockp, void (*ctrl)(void), int disableFiq);
extern void FUN_037fc63c(void);
int OS_TryLockCartridge(unsigned short id)
{
    return FUN_037fc52c(id, (OSLockWord *)0x02ffffe8, FUN_037fc63c, 1);
}
