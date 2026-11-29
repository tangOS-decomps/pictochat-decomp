// decomp: module=arm7 addr=0x022c0afc name=Main_VBlankIntr
// flags: -O4,s

// V-blank handler: runs FUN_022caae4 when it is enabled, then sets the
// V-blank bit of the IRQ check flag at 0x0380fff8.

#pragma thumb on
extern void FUN_022caae4(void);
void Main_VBlankIntr(void)
{
    if (*(int *)0x03806e9c != 0)
        FUN_022caae4();
    *(volatile unsigned int *)0x0380fff8 |= 1;
}
