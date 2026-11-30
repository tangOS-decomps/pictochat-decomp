// decomp: module=arm7 addr=0x022d3b3c name=WMSP_GetWirelessCounter
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// The confirm of WL request 0x0307: the 0xb4 bytes of counters follow the
// header.
typedef struct WlCounterConfirm {
    WlConfirm hdr;                  // 0x00
    u16 pad;                        // 0x06
    u8 counter[0xb4];               // 0x08
} WlCounterConfirm;

// The reply to the ARM9 carries the same block.
typedef struct WMCounterReply {
    u16 apiid;                      // 0x00
    u16 errcode;                    // 0x02
    u16 wlCmdID;                    // 0x04
    u16 wlResult;                   // 0x06
    u8 counter[0xb4];               // 0x08
} WMCounterReply;

void WMSP_GetWirelessCounter(void)
{
    u16 result;
    WlCounterConfirm *cf;
    u8 buf[0x200];

    cf = (WlCounterConfirm *)FUN_022d0948((WlRequest *)buf);
    result = cf->hdr.resultCode;

    if (result != 0) {
        WMCounterReply *p = FUN_037d14bc();
        p->apiid = 0x20;
        p->errcode = 1;
        p->wlCmdID = 0x307;
        p->wlResult = result;
        FUN_037d1464(p);
    } else {
        WMCounterReply *p = FUN_037d14bc();
        p->apiid = 0x20;
        p->errcode = 0;
        FUN_037cb78c(cf->counter, p->counter, 0xb4);
        FUN_037d1464(p);
    }
}
