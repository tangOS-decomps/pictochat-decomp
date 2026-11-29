// decomp: module=unk_autoload_0 addr=0x02339e00 name=RtcBCD2HEX
// Converts up to eight packed BCD digits to binary. Returns 0 if any digit
// is not 0-9.

#include "include/rtc.h"

#pragma thumb on

u32 RtcBCD2HEX(u32 bcd)
{
    u32 hex = 0;
    s32 i;
    s32 w;

    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xf) >= 0xa) {
            return hex;
        }
    }
    for (i = 0, w = 1; i < 8; i++, w *= 10) {
        hex += ((bcd >> (i * 4)) & 0xf) * w;
    }
    return hex;
}
