// decomp: module=arm7 addr=0x022da448 name=WlWork_RemoveStation
// flags: -noThumb
// Tears down chat entry `idx`: releases its resources, clears the first
// halfword of its 0x1c-byte record and decrements the live-entry counter.
extern void WlTx_CancelAid(int idx);

void WlWork_RemoveStation(int idx)
{
    WlTx_CancelAid(idx);
    *(unsigned short *)(*(unsigned char **)(*(unsigned char **)0x0380fff4 + 0x31c) + idx * 0x1c) = 0;
    *(unsigned short *)(*(unsigned char **)0x0380fff4 + 0x52c) -= 1;
}
