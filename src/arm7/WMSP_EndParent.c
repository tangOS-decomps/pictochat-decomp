// decomp: module=arm7 addr=0x022d1320 name=WMSP_EndParent
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern WlConfirm *WlReq_MlmeDeauth(void *work, const void *mac, int reason);
extern WlConfirm *FUN_022cfda4(void *work, int mode);

// Request handler: stops being a parent. Only legal in WM_STATE_PARENT;
// anything else is answered with (9, 3). Every still-connected child in
// child_bitmap is deauthenticated (retried up to twice while the attempt
// keeps reporting the transient results 7 or 0xc), its bit cleared under the
// interrupt lock and its last-receive tick zeroed, then the ARM9 is told.
// Afterwards the WL driver is reset (state WM_STATE_CLASS1) and set idle
// (WM_STATE_IDLE), the WEP setup and MP sizes are cleared, and the final
// (9, 0) reply goes out.
//
// The lock hands back a token in r0 that the unlock takes straight back: the
// ROM never touches r0 between the two calls, which is why every temporary in
// the slot-clearing block is coloured one register higher.
void WMSP_EndParent(void)
{
    u8 mac[8];
    u8 work[0x200];
    // Declaration order picks the callee-saved colouring: i -> r8, n -> sb,
    // status -> sl, which is what the ROM uses.
    int i;
    int n;
    WMStatus *status = wmspW.status;
    WMCallback *m;
    WlConfirm *r;
    u16 result;
    u32 state;

    if (status->state != WM_STATE_PARENT) {
        m = FUN_037d14bc();
        m->apiid = 9;
        m->errcode = 3;
        FUN_037d1464(m);
        return;
    }

    status->pparam.entryFlag = 0;

    for (i = 1; i < 0x10; i++) {
        if (status->child_bitmap & (1 << i)) {
            FUN_037cb8b4(status->childMacAddress[i - 1], mac, WM_SIZE_BSSID);

            n = 0;
            while (n < 2) {
                r = WlReq_MlmeDeauth(work, mac, 3);
                if (r->resultCode == 0) {
                    break;
                }
                if (r->resultCode != 7 && r->resultCode != 0xc) {
                    break;
                }
                n = n + 1;
            }

            state = FUN_037cb520();
            if (status->child_bitmap & (1 << i)) {
                status->child_bitmap = status->child_bitmap & ~(1 << i);
                status->mp_readyBitmap = status->mp_readyBitmap & ~(1 << i);
                status->mp_lastRecvTick[i] = 0;
                FUN_037cb534(state);
                WMSP_IndicateDisconnectionFromMyself(1, (u16)i, mac);
            } else {
                FUN_037cb534(state);
            }
        }
    }

    r = FUN_022cfda4(work, 1);
    result = r->resultCode;
    if (result != 0) {
        WMSP_ReplyEndParentError(0, result);
        return;
    }

    status->beaconIndicateFlag = 0;
    status->state = WM_STATE_CLASS1;

    r = FUN_022d08d4((WlRequest *)work);
    result = r->resultCode;
    if (result != 0) {
        WMSP_ReplyEndParentError(0x302, result);
        return;
    }

    status->state = WM_STATE_IDLE;
    status->wep_flag = FALSE;
    status->wepMode = 0;
    FUN_037cb820(status->wepKey, 0, WM_SIZE_WEPKEY);
    FUN_022ce784();

    m = FUN_037d14bc();
    m->apiid = 9;
    m->errcode = 0;
    FUN_037d1464(m);
}
