// flags: -noThumb

unsigned int WlHw_SetPowerState(unsigned int value)
{
    *(unsigned short *)(*(int *)0x0380FFF4 + 0x354) =
        (unsigned short)(value >> 1);
    *(volatile unsigned short *)0x0480803C = (unsigned short)value;
    return 0;
}
