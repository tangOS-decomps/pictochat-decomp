// decomp: module=unk_autoload_0 addr=0x023398b0 name=FUN_023398b0
#pragma thumb on

extern void OS_SpinWaitSysCycles(int value);
extern int PM_GetLCDPower(void);
extern int FUN_02339374(int type, int value);
extern int FUN_02339780(int value);

void FUN_023398b0(void)
{
    int type = 2;
    int value = 0;

    OS_SpinWaitSysCycles(0x360000);
    if (PM_GetLCDPower() == 1)
        return;

    while (FUN_02339374(type, value) != 0)
        ;

    if (FUN_02339780(1) != 0)
        return;

    type = 5;
    value = 1;
    do {
        OS_SpinWaitSysCycles(type);
    } while (FUN_02339780(value) == 0);
}
