// decomp: module=arm7 addr=0x022c5dfc name=OS_SetCurrentHeap
// flags: -O4,s -noThumb

// Atomically swaps the word pointed at by slot `i` of the pointer table at
// G_03805168 and hands back the previous value. The interrupt state from
// OS_DisableInterrupts rides in r0 untouched all the way to OS_RestoreInterrupts.
// NOTE: verify with --size 0x34, not funcs.json's 0x30 - the boundary excludes
// this function's own trailing pool word.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);

extern int *G_03805168[];

int OS_SetCurrentHeap(int i, int value)
{
    int state = OS_DisableInterrupts();
    int *slot = G_03805168[i];
    int old = *slot;

    *slot = value;
    OS_RestoreInterrupts(state);
    return old;
}
