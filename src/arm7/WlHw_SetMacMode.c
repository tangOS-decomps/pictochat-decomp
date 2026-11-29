// decomp: module=arm7 addr=0x022d6f6c name=WlHw_SetMacMode
// flags: -O4,s -noThumb
//
// The work area is read through its fixed address rather than an extern: with
// an extern the pool order stays the same but mwcc swaps the two base registers.

typedef struct WlWork {
    unsigned char pad0[0x32e];
    unsigned short mode;            /* +0x32e */
    unsigned char pad1[0x10];
    unsigned int flags;             /* +0x340 */
    unsigned char pad2[0x0c];
    unsigned short modeCopy;        /* +0x350 */
    unsigned short unk_352;         /* +0x352 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
extern void WlParam_SetPowerMgtMode(unsigned short value);

#define REG_W_MODE_WEP (*(volatile unsigned short *)0x04808006)

int WlHw_SetMacMode(unsigned short mode)
{
    if (mode > 3) {
        return 5;
    }
    WL_WORK->mode = mode;
    WL_WORK->modeCopy = mode;
    REG_W_MODE_WEP = (REG_W_MODE_WEP & 0xfff8) | mode;
    WlParam_SetPowerMgtMode(WL_WORK->unk_352);
    WL_WORK->flags |= 8;
    return 0;
}
