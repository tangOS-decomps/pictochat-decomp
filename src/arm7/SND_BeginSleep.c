// decomp: module=arm7 addr=0x022c7574 name=SND_BeginSleep
// flags: -O4,s

#pragma thumb on

extern void SVC_SoundBiasReset(int wait);
extern void FUN_022c7394(unsigned int cycles);  /* veneer to OS_SpinWait */
extern void FUN_022ca91c(int on);

#define REG_SOUNDCNT_8  (*(volatile unsigned char *)0x04000501)
#define REG_POWCNT2     (*(volatile unsigned short *)0x04000304)

void SND_BeginSleep(void)
{
    REG_SOUNDCNT_8 &= ~0x80;
    SVC_SoundBiasReset(0x80);
    FUN_022c7394(0x40000);
    FUN_022ca91c(0);
    REG_POWCNT2 &= ~1;
}
