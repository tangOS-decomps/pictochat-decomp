// decomp: module=arm7 addr=0x022d6158 name=WMSP_InitWlDevice
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// The confirms of the WL "get" requests this reads: the data starts right
// after the result code.
typedef struct WlInfoConfirm {
    WlConfirm hdr;                  // 0x00
    u16 data06;                     // 0x06: 0x0283: the enabled channels; 0x0306: wlVersion starts here
    u8 pad08[6];
    u16 macVersion;                 // 0x0e (0x0306)
    u16 bbpVersion[2];              // 0x10 (0x0306)
    u16 rfVersion;                  // 0x14 (0x0306)
} WlInfoConfirm;

extern void WlReq_SetLifeTime(void *buf, int a, int b, int c);
extern WlConfirm *WlReq_SetParam0215(void *buf, int a);

// Runs the wireless bring-up sequence against a 0x200-byte request buffer:
// each WL request is issued through its own helper and, if it reports a
// non-zero result, the caller gets the request code in *stage and the result
// in *result and the whole thing fails (returns 0). On the way it fills the
// status block: enabled and allowed channels, the MP lifetime, rate and
// preamble, the firmware/MAC/BB/RF versions and this console's MAC address.
// Returns 1 on success.
int WMSP_InitWlDevice(u16 *stage, u16 *result)
{
    u8 buf[0x200];
    WlInfoConfirm *r;
    WMStatus *status;
    vu16 *reg;
    u32 chan;

    status = wmspW.status;

    r = (WlInfoConfirm *)FUN_022d0904((WlRequest *)buf);
    if (r->hdr.resultCode != 0) {
        *stage = 0x304;
        *result = r->hdr.resultCode;
        return 0;
    }

    r = (WlInfoConfirm *)FUN_022d08d4((WlRequest *)buf);
    if (r->hdr.resultCode != 0) {
        *stage = 0x302;
        *result = r->hdr.resultCode;
        return 0;
    }

    reg = (vu16 *)0x04808124;
    reg[0] = 0xc8;
    reg[2] = 0x7d0;
    reg[0x16] = 0x202;

    r = (WlInfoConfirm *)FUN_022d0890((WlRequest *)buf);
    if (r->hdr.resultCode != 0) {
        *stage = 0x283;
        *result = r->hdr.resultCode;
        return 0;
    }

    chan = r->data06;
    status->enableChannel = (u16)chan;
    status->allowedChannel = FUN_037d1510((chan << 15) >> 16);

    WlReq_SetLifeTime(buf, 0xffff, 0x28, 5);
    status->mp_lifeTimeTick = 0x001ff621;
    status->rate = 2;
    status->preamble = 1;

    r = (WlInfoConfirm *)FUN_022d0930((WlRequest *)buf);
    if (r->hdr.resultCode != 0) {
        *stage = 0x306;
        *result = r->hdr.resultCode;
        return 0;
    }
    FUN_037cb78c(&r->data06, status->wlVersion, 8);
    status->macVersion = r->macVersion;
    status->bbpVersion[0] = r->bbpVersion[0];
    status->bbpVersion[1] = r->bbpVersion[1];
    status->rfVersion = r->rfVersion;

    r = (WlInfoConfirm *)FUN_022d0878((WlRequest *)buf);
    if (r->hdr.resultCode != 0) {
        *stage = 0x281;
        *result = r->hdr.resultCode;
        return 0;
    }
    FUN_037cb8b4(&r->data06, status->MacAddress, WM_SIZE_BSSID);

    r = (WlInfoConfirm *)WlReq_SetParam0215(buf, 1);
    if (r->hdr.resultCode != 0) {
        *stage = 0x215;
        *result = r->hdr.resultCode;
        return 0;
    }
    return 1;
}
