//cpp
// decomp: module=unk_autoload_0 addr=0x02331dac name=FUN_02331dac

// Under the lock, tears down through OSi_UnsetTimerReserved(1) and clears the halfword
// flag at G_023c0af0 if it was set.

#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(void);
extern void OSi_UnsetTimerReserved(int);
extern void OS_RestoreInterrupts(int);
extern unsigned short G_023c0af0[];
void FUN_02331dac(void)
{
    int v = OS_DisableInterrupts();
    if (G_023c0af0[0] != 0) {
        OSi_UnsetTimerReserved(1);
        G_023c0af0[0] = 0;
    }
    OS_RestoreInterrupts(v);
}
}
