// decomp: module=arm7 addr=0x022c0a50 name=Main_DisableIrq
// flags: -O4,s

// Clears REG_IME and returns its old value (a private copy of OS_DisableIrq).

#pragma thumb on
#define REG_IME (*(volatile unsigned short *)0x04000208)
unsigned short Main_DisableIrq(void)
{
    unsigned short prev = REG_IME;
    REG_IME = 0;
    return prev;
}
