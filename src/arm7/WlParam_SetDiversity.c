// decomp: module=arm7 addr=0x022d7444 name=WlParam_SetDiversity
// flags: -O4,s -noThumb
//
// Flag setter in the WlParam_SetBeaconSendRecvInd family for the bit word at work+0x33a:
// select 0 copies value into bit 5, select 1 (only allowed in mode 1) clears
// it; bit 4 records select, and W register 0x290 gets bit5 ^ bit3.

typedef struct WlWork {
    unsigned char pad0[0x32e];
    unsigned short mode;            /* +0x32e */
    unsigned char pad1[0x0a];
    unsigned short b0 : 1;          /* +0x33a */
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short b4 : 1;
    unsigned short b5 : 1;
    unsigned short b6 : 1;
    unsigned short b7 : 1;
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define REG_W_0290 (*(volatile unsigned short *)0x04808290)

int WlParam_SetDiversity(unsigned int select, unsigned int value)
{
    if (select > 1 || value > 1) {
        return 5;
    }
    switch (select) {
    case 0:
        WL_WORK->b5 = value;
        break;
    case 1:
        if (WL_WORK->mode != 1) {
            return 0xb;
        }
        WL_WORK->b5 = 0;
        break;
    }
    WL_WORK->b4 = select;
    REG_W_0290 = WL_WORK->b5 ^ WL_WORK->b3;
    return 0;
}
