// decomp: module=arm7 addr=0x022c4b60 name=OS_UnlockCartridge
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Releases the cartridge lock word (0x02ffffe8) with FIQ disabled.

typedef struct OSLockWord {
    unsigned int lockFlag;
    unsigned short ownerID;
    unsigned short extension;
} OSLockWord;

extern int FUN_037fc4a0(unsigned short id, OSLockWord *lockp, void (*ctrl)(void), int disableFiq);
extern void FUN_037fc640(void);
int OS_UnlockCartridge(unsigned short id)
{
    return FUN_037fc4a0(id, (OSLockWord *)0x02ffffe8, FUN_037fc640, 1);
}
