// decomp: module=arm7 addr=0x022d2ad8 name=WMSP_IndicateDisconnectionFromMyself
// flags: -O4,s -noThumb
// size: 0xc4 - the nominal 0xbc excludes the two trailing pool words
// (wmspW + 0x1000 and 0x0000f001).
#include "include/wm_sp_arm7.h"

// Tells the ARM9 that this side dropped a connection, with one of two
// callback blocks. A parent (mode non-zero) gets the type-8 block: peer MAC
// at +0xa, the child's aid at +0x10, the 0xf001 state code at +0x12 and
// mp_parentSize/mp_childSize at +0x2c/+0x2e. A child (mode zero) gets the
// type-0xc block: its own aid at +0xa, the 0xf001 code at +0xc, the parent
// MAC at +0x10 and the two sizes at +0x16/+0x18. Both carry the fixed reason
// 0x1a at +0x8 and errcode 0 at +0x2.
void WMSP_IndicateDisconnectionFromMyself(int mode, u16 id, const void *mac)
{
    u16 *msg;
    WMStatus *status;

    status = wmspW.status;
    msg = FUN_037d14bc();

    msg[1] = 0;
    if (mode != 0) {
        msg[0] = 8;
        msg[4] = 0x1a;
        msg[9] = 0xf001;
        msg[8] = id;
        FUN_037cb8b4(mac, &msg[5], 6);
        msg[0x16] = status->mp_parentSize;
        msg[0x17] = status->mp_childSize;
    } else {
        msg[0] = 0xc;
        msg[4] = 0x1a;
        msg[6] = 0xf001;
        msg[5] = status->aid;
        FUN_037cb8b4(mac, &msg[8], 6);
        msg[0xb] = status->mp_parentSize;
        msg[0xc] = status->mp_childSize;
    }
    FUN_037d1464(msg);
}
