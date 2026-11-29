// decomp: module=arm7 addr=0x022c554c name=FUN_022c554c
// flags: -noThumb

// Takes the global lock and bumps the refcount word at G_03804f68[1], but only
// while it is short of saturation, returning its pre-increment value. On the
// saturated path nothing is stored and the result is left undefined - which is
// exactly why the ROM's `mov r4, r3` is conditional and r4 has no initialiser.
// The interrupt state from OS_DisableInterrupts rides in r0 untouched all the way to
// OS_RestoreInterrupts, which keeps r0 out of the temp pool and shifts every other
// allocation up one register.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern unsigned int G_03804f68[];

unsigned int FUN_022c554c(void)
{
    unsigned int old;
    int e = OS_DisableInterrupts();
    if (G_03804f68[1] < 0xffffffff) {
        old = G_03804f68[1];
        G_03804f68[1] = old + 1;
    }
    OS_RestoreInterrupts(e);
    return old;
}
