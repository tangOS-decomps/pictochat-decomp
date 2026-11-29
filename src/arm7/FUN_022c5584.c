// decomp: module=arm7 addr=0x022c5584 name=FUN_022c5584
// flags: -noThumb

// The release half of FUN_022c554c: under the same critical section it drops
// the refcount word at G_03804f68[1] by one and hands back the pre-decrement
// value. Unlike the acquire side the "already at the floor" answer is a
// defined 0. The interrupt state from OS_DisableInterrupts rides in r0 untouched all
// the way to OS_RestoreInterrupts, which is what keeps r0 out of the temp pool and
// shifts every other allocation up one register.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern unsigned int G_03804f68[];

unsigned int FUN_022c5584(void)
{
    unsigned int old;
    int e = OS_DisableInterrupts();
    old = 0;
    if (G_03804f68[1] != 0) {
        old = G_03804f68[1];
        G_03804f68[1] = old - 1;
    }
    OS_RestoreInterrupts(e);
    return old;
}
