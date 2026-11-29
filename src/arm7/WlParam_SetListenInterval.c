// decomp: module=arm7 addr=0x022d77b8 name=WlParam_SetListenInterval
// flags: -O4,s -noThumb

// Stores a 1..255 listen interval into +0x3b4 of the ARM7 state block.
// Out-of-range values are rejected with code 5.

int WlParam_SetListenInterval(unsigned short v)
{
    if (v < 1 || v > 255) {
        return 5;
    }
    *(unsigned short *)(*(int *)0x0380fff4 + 0x3b4) = v;
    return 0;
}
