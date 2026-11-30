// decomp: module=arm7 addr=0x022c0a60 name=Main_SetSyncFlags
// flags: -O4,s

// ORs bits into the ARM9/ARM7 handshake word at 0x02fff890 while holding
// the lock word in front of it, with interrupts off. The unused REG_IME
// read before the restore is what an inlined OS_RestoreIrq leaves behind.

#include "include/os_wram_arm7.h"
#include "include/sp_main.h"

#pragma thumb on
#define REG_IME (*(volatile unsigned short *)0x04000208)
extern unsigned short Main_DisableIrq(void);
void Main_SetSyncFlags(unsigned int bits)
{
    SpSyncArea *sync = &SP_BOOT_INFO->sync;
    unsigned short ime = Main_DisableIrq();
    unsigned short prev;
    FUN_022c0a98(0xae, &sync->lock, 0);
    sync->flags |= bits;
    FUN_022c0aa4(0xae, &sync->lock, 0);
    prev = REG_IME;
    REG_IME = ime;
}
