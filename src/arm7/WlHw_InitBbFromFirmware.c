// decomp: module=arm7 addr=0x022d8794 name=WlHw_InitBbFromFirmware
// flags: -O4,s -noThumb
// size: 0x68 - includes the trailing pool word.

// Streams 0x69 entries out to the codec: for each index i, reads register
// 0x64+i into a scratch word and hands it to WlHw_WriteBb, then issues the
// final 0x5a/2 command.
//
// WlHw_WriteBb's own definition takes unsigned short parameters, but this call
// site passes the scratch word straight through (`ldr r1,[sp]` with no
// narrowing), so the extern is declared with int parameters here - a u16
// parameter makes mwcc insert the lsl/lsr pair the ROM does not have.

extern void WlWork_ReadFirmwareData(int index, int n, unsigned char *dst);
extern unsigned int WlHw_WriteBb(int cmd, int data);

void WlHw_InitBbFromFirmware(void)
{
    int buf;
    unsigned int i;
    int reg;

    *(volatile unsigned short *)0x04808160 = 0x100;
    buf = 0;
    reg = 0x64;
    for (i = 0; i < 0x69; i++) {
        WlWork_ReadFirmwareData(reg, 1, (unsigned char *)&buf);
        WlHw_WriteBb(i, buf);
        reg++;
    }
    WlHw_WriteBb(0x5a, 2);
}
