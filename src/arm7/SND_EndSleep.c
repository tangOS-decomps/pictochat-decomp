// decomp: module=arm7 addr=0x022c75ac name=SND_EndSleep
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

#pragma thumb on

extern void FUN_022c7394(unsigned int cycles);  /* veneer to OS_SpinWait */
extern void FUN_022ca91c(int on);

#define REG_SOUNDCNT_8  (*(volatile unsigned char *)0x04000501)
#define REG_POWCNT2     (*(volatile unsigned short *)0x04000304)

void SND_EndSleep(void)
{
    REG_POWCNT2 |= 1;
    FUN_022ca91c(1);
    SVC_SoundBiasSet(0x100);
    FUN_022c7394(0x7ab80);
    REG_SOUNDCNT_8 |= 0x80;
}
