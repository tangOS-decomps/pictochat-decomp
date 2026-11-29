// decomp: module=arm7 addr=0x022c4b10 name=OS_LockCartridge
// flags: -O4,s -noThumb
// Drives the transfer helper until it reports nothing left to do, waiting
// 0x400 ticks between attempts.
extern void FUN_022c49bc(int delay);
extern int OSi_DoTryLockByWord(void *ctx, void *a, void *b, int mode);

void OS_LockCartridge(void *ctx)
{
    while (OSi_DoTryLockByWord(ctx, (void *)0x02ffffe8, (void *)0x037fc63c, 1) > 0) {
        FUN_022c49bc(0x400);
    }
}
