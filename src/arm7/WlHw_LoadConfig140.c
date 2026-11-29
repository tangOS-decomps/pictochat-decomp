// decomp: module=arm7 addr=0x022d7c08 name=WlHw_LoadConfig140
// flags: -O4,s -noThumb
//
// Programs W register 0x140 from the firmware word at 0x58 (default 0xe2e2),
// with the adjustment used when WlParam_GetRateCost reports 0x14.

#define REG_W_0BC    (*(volatile unsigned short *)0x048080bc)
#define REG_W_CONFIG_140 (*(volatile unsigned short *)0x04808140)

extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);
extern int WlParam_GetRateCost(void);

void WlHw_LoadConfig140(void)
{
    unsigned int value = 0xe2e2;

    WlWork_ReadFirmwareData(0x58, 2, &value);
    value += 0x202;
    if (WlParam_GetRateCost() == 0x14) {
        value -= 0x6161;
        if (REG_W_0BC & 2) {
            value -= 0x6060;
        }
    }
    REG_W_CONFIG_140 = value;
}
