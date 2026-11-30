// decomp: module=arm7 addr=0x022ce5f0 name=WlRssi_ToLinkLevel
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Buckets an RSSI value into link level 0-3. The band widths depend on the
// platform byte of the parent we are connected to: 8 uses the wide bands
// (0x16 / 0x1c / 0x22), everything else the narrow ones (8 / 0xe / 0x14).
// Every arm returns through r0 in place, which is what gives the ROM its
// chain of movlo/bxlo pairs.
// NOTE: verify with --size 0x68, not funcs.json's 0x64 - the stated size
// excludes this function's own trailing pool word.
u32 WlRssi_ToLinkLevel(u32 rssi)
{
    if (wmspW.wm7buf->connectPInfo.gameInfo.platform == 8) {
        if (rssi < 0x16) {
            return 0;
        }
        if (rssi < 0x1c) {
            return 1;
        }
        if (rssi < 0x22) {
            return 2;
        }
        return 3;
    }

    if (rssi < 8) {
        return 0;
    }
    if (rssi < 0xe) {
        return 1;
    }
    if (rssi < 0x14) {
        return 2;
    }
    return 3;
}
