// decomp: module=arm7 addr=0x022c6a78 name=FUN_022c6a78
// flags: -O4,s -noThumb

// Marks a wifi work item as "done" (+0x24 = 1) under an interrupt-disabled
// critical section; if a completion callback is still installed at +0x00 it is
// run once through FUN_022c688c and then cleared.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void FUN_022c688c(int *work);

void FUN_022c6a78(int *work)
{
    int state = OS_DisableInterrupts();

    work[9] = 1;
    if (work[0] == 0) {
        OS_RestoreInterrupts(state);
    } else {
        FUN_022c688c(work);
        work[0] = 0;
        OS_RestoreInterrupts(state);
    }
}
