// decomp: module=arm7 addr=0x022c75e8 name=SND_SetMasterVolume
// flags: -O4,s

#pragma thumb on

#define REG_SOUNDCNT_VOL (*(volatile unsigned char *)0x04000500)

void SND_SetMasterVolume(int volume)
{
    REG_SOUNDCNT_VOL = (unsigned char)volume;
}
