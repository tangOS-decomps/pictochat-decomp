// decomp: module=arm7 addr=0x022d7774 name=WlParam_SetDtimPeriod
// flags: -O4,s -noThumb

// Stores a 1..255 DTIM period into +0x3b8 of the ARM7 state block and into
// the hardware register at 0x0480808e, and restarts the DTIM count at
// 0x04808088. Out-of-range values are rejected with code 5.

int WlParam_SetDtimPeriod(unsigned short v)
{
    if (v < 1 || v > 255) {
        return 5;
    }
    *(unsigned short *)(*(int *)0x0380fff4 + 0x3b8) = v;
    *(volatile unsigned short *)0x0480808e = v;
    *(volatile unsigned short *)0x04808088 = 0;
    return 0;
}
