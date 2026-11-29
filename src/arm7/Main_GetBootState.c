// decomp: module=arm7 addr=0x022c0570 name=Main_GetBootState
// flags: -O4,s

// Returns the boot state word the ARM9 and ARM7 share at 0x02fff884.

#pragma thumb on
unsigned int Main_GetBootState(void)
{
    return *(volatile unsigned int *)0x02fff884;
}
