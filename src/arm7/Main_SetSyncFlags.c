// decomp: module=arm7 addr=0x022c0a60 name=Main_SetSyncFlags
// flags: -O4,s

// ORs bits into the ARM9/ARM7 handshake word at 0x02fff890 while holding
// the lock word in front of it, with interrupts off. The unused REG_IME
// read before the restore is what an inlined OS_RestoreIrq leaves behind.

#pragma thumb on
#define REG_IME (*(volatile unsigned short *)0x04000208)
typedef struct SyncArea {
    unsigned int lockFlag;
    unsigned short ownerId;
    unsigned short extension;
    unsigned int flags;
} SyncArea;
extern unsigned short Main_DisableIrq(void);
extern int FUN_022c0a98(unsigned short id, SyncArea *lock, void (*ctrl)(void));
extern int FUN_022c0aa4(unsigned short id, SyncArea *lock, void (*ctrl)(void));
void Main_SetSyncFlags(unsigned int bits)
{
    SyncArea *sync = (SyncArea *)0x02fff888;
    unsigned short ime = Main_DisableIrq();
    unsigned short prev;
    FUN_022c0a98(0xae, sync, 0);
    sync->flags |= bits;
    FUN_022c0aa4(0xae, sync, 0);
    prev = REG_IME;
    REG_IME = ime;
}
