// decomp: module=arm7 addr=0x022d80d4 name=WlHw_RestoreAid
// flags: -O4,s -noThumb

// Reloads W_AID_LOW (0x04808028) from the association ID WlHw_SetAid saved.

void WlHw_RestoreAid(void)
{
    *(volatile unsigned short *)0x04808028 = *(unsigned short *)(*(int *)0x0380fff4 + 0x3ae);
}
