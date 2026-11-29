// decomp: module=arm7 addr=0x022d867c name=WlHw_CalcBbConfigCrc
// flags: -O4,s -noThumb

extern void WlWork_ReadFirmwareData(int index, int count, void *buf);
extern int WlMem_UpdateCrc16(unsigned int byte, int acc);

int WlHw_CalcBbConfigCrc(void)
{
    unsigned int buf;
    int n;
    unsigned int i;
    int acc;

    acc = 0;
    buf = 0;
    for (i = 0, n = 0x64; i < 0x69; i++, n++) {
        WlWork_ReadFirmwareData(n, 1, &buf);
        if (i == 1) {
            buf &= 0x80;
        }
        acc = WlMem_UpdateCrc16(buf & 0xff, acc);
    }
    return acc;
}
