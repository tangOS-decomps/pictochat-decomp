// decomp: module=arm7 addr=0x022d9e04 name=WlWork_SetStationFlag
// flags: -O4,s -noThumb

// Sets bit `bit` of the flag word at +0x530 of the ARM7 state block (the
// counterpart of WlWork_ClearStationFlag and WlWork_GetStationFlag).

void WlWork_SetStationFlag(unsigned int bit)
{
    unsigned short *p = (unsigned short *)(*(int *)0x0380fff4 + 0x530);

    *p |= 1 << bit;
}
