// decomp: module=arm7 addr=0x022d3ad4 name=WMSP_InitWirelessCounter
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// Sends WL request 0x0305 (clear the counters) and replies with type 0x1f:
// on a non-zero result the long form carrying the WL command and result,
// otherwise the short form.
void WMSP_InitWirelessCounter(void)
{
    u8 buf[0x200];
    WlConfirm *cf;
    u16 *p;
    u16 result;

    cf = FUN_022d0918((WlRequest *)buf);
    result = cf->resultCode;
    if (result != 0) {
        p = FUN_037d14bc();
        p[0] = 0x1f;
        p[1] = 1;
        p[2] = 0x305;
        p[3] = result;
        FUN_037d1464(p);
    } else {
        p = FUN_037d14bc();
        p[0] = 0x1f;
        p[1] = 0;
        FUN_037d1464(p);
    }
}
