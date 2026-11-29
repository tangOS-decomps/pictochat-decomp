// decomp: module=arm7 addr=0x022d984c name=WlIntr_AckRfWakeup
// flags: -O4,s -noThumb

// Acknowledges W_IF bit 11 (RF wake-up) at 0x04808010.

void WlIntr_AckRfWakeup(void)
{
    *(volatile unsigned short *)0x04808010 = 0x800;
}
