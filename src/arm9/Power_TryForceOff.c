// decomp: module=itcm addr=0x01ff824c name=Power_TryForceOff
extern int FUN_02339250(int, int, int, int, int); /* PM utility command send, busy -> 1 */
extern void OS_DisableInterrupts(void);

int Power_TryForceOff(void)
{
    int zero = 0;

    if (FUN_02339250(0x15, zero, zero, zero, zero) == 0) {
        OS_DisableInterrupts();
        for (;;) {}
    }
    return 1;
}
