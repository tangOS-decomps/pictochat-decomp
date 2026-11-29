// decomp: module=arm7 addr=0x022c5350 name=OS_WakeupThreadDirect
// flags: -noThumb

extern int OS_DisableInterrupts(void);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(int state);

void OS_WakeupThreadDirect(char *object)
{
    int state = OS_DisableInterrupts();
    *(int *)(object + 0x48) = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}
