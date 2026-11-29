// decomp: module=arm7 addr=0x022d8f04 name=WlHw_StopMac
// flags: -O4,s -noThumb

// Stops the MAC by clearing W_MODE_RST (0x04808004), then polls W_RF_STATUS
// (0x04808214) up to 16 times for idle (0) or 9.

void WlHw_StopMac(void)
{
    volatile unsigned short *rfStatus;
    unsigned short status;
    int i;

    *(volatile unsigned short *)0x04808004 = 0;
    rfStatus = (volatile unsigned short *)0x04808214;
    for (i = 16; i != 0; i--) {
        status = *rfStatus;
        if (status == 0 || status == 9) {
            return;
        }
    }
}
