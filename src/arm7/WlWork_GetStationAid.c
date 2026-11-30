// flags: -noThumb

unsigned short WlWork_GetStationAid(int idx)
{
    int base = *(int *)(*(int *)0x0380FFF4 + 0x31c);
    return *(unsigned short *)(base + idx * 0x1c + 2);
}
