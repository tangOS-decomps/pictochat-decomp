// decomp: module=arm7 addr=0x022d9ffc name=WlWork_GetStationState
// flags: -noThumb

unsigned short WlWork_GetStationState(int idx)
{
    int base = *(int *)(*(int *)0x0380FFF4 + 0x31c);
    return *(unsigned short *)(base + idx * 0x1c);
}
