// decomp: module=arm7 addr=0x022d7f1c name=WlHw_OnFirstStation
// flags: -O4,s -noThumb

// Run by WlWork_AllocAid when the first station gets an AID: clears the flag
// at +0x3ea of the ARM7 state block and sets bit 1 of W_POWER_TX (0x04808038).

void WlHw_OnFirstStation(void)
{
    *(unsigned short *)(*(int *)0x0380fff4 + 0x3ea) = 0;
    *(volatile unsigned short *)0x04808038 |= 2;
}
