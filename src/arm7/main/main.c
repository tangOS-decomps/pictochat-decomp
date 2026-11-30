// flags: -O4,s

#pragma push
// Returns the boot state word the ARM9 and ARM7 share at 0x02fff884.

#pragma thumb on
unsigned int Main_GetBootState(void)
{
    return *(volatile unsigned int *)0x02fff884;
}
#pragma pop
