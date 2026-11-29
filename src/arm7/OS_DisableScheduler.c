// decomp: module=arm7 addr=0x022c554c name=OS_DisableScheduler
// flags: -noThumb

// Raises the scheduler-disable count (G_03804f68[1]) unless it is already at
// its maximum and returns the old count. On the saturated path the result is
// left unset, which is why the ROM's `mov r4, r3` is conditional.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern unsigned int G_03804f68[];

unsigned int OS_DisableScheduler(void)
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
