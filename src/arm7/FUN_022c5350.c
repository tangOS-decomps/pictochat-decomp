// decomp: module=arm7 addr=0x022c5350 name=FUN_022c5350
// flags: -noThumb

extern int OS_DisableInterrupts(void);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(int state);

void FUN_022c5350(char *object)
{
    int state = OS_DisableInterrupts();
    *(int *)(object + 0x48) = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}
