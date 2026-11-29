// decomp: module=arm7 addr=0x022c6a78 name=OS_CancelVAlarm
// flags: -O4,s -noThumb

// Marks a wifi work item as "done" (+0x24 = 1) under an interrupt-disabled
// critical section; if a completion callback is still installed at +0x00 it is
// run once through OSi_DetachVAlarm and then cleared.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OSi_DetachVAlarm(int *work);

void OS_CancelVAlarm(int *work)
{
    int state = OS_DisableInterrupts();

    work[9] = 1;
    if (work[0] == 0) {
        OS_RestoreInterrupts(state);
    } else {
        OSi_DetachVAlarm(work);
        work[0] = 0;
        OS_RestoreInterrupts(state);
    }
}
