// decomp: module=arm7 addr=0x022d7cf0 name=WlHw_SetPowerState
// flags: -noThumb

unsigned int WlHw_SetPowerState(unsigned int value)
{
    *(unsigned short *)(*(int *)0x0380FFF4 + 0x354) =
        (unsigned short)(value >> 1);
    *(volatile unsigned short *)0x0480803C = (unsigned short)value;
    return 0;
}
