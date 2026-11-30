// decomp: module=arm7 addr=0x022ce1d8 name=WlReq_Send
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern void FUN_022ce250(void);

// Hands a request block to the WL driver thread (wmspW.wlRequestQ) and waits
// for it to come back on wmspW.wlConfirmQ with the confirm appended. A
// confirm result of 0xe is fatal: the ARM9 gets (0x80, 0x13, 0x18) and the
// ARM7 stops.
WlRequest *WlReq_Send(WlRequest *req)
{
    WlRequest *p;

    FUN_037c9e90(&wmspW.wlRequestQ, req, 1);
    FUN_037c9f1c(&wmspW.wlConfirmQ, &p, 1);

    if (WL_REQ_CONFIRM(p)->resultCode == 0xe) {
        u16 *m = FUN_037d14bc();
        m[0] = 0x80;
        m[1] = 0x13;
        m[2] = 0x18;
        FUN_037d1464(m);
        FUN_022ce250();
        FUN_037cb674();
    }

    return p;
}
