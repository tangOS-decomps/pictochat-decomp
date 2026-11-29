//cpp
// decomp: module=unk_autoload_0 addr=0x023381ac name=FUN_023381ac
// verify: python tools/match.py --c src/arm9/FUN_023381ac.cpp --func FUN_023381ac --addr 0x023381ac --size 0x20 --module unk_autoload_0 --version 2.0/sp1

// Writes one slot of the table at +0x3c under the object lock and flushes just
// that word.

#pragma thumb on
extern "C" {
typedef struct Tbl {
    char pad[0x3c];
    int slot[1];
} Tbl;
extern void SNDi_LockMutex(Tbl *);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, int);
void FUN_023381ac(Tbl *t, int i, int v)
{
    SNDi_LockMutex(t);
    t->slot[i] = v;
    DC_StoreRange(&t->slot[i], 4);
    SNDi_UnlockMutex();
}
}
