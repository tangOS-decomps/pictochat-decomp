// decomp: module=arm7 addr=0x022d1518 name=WMSP_StartScan
// flags: -O4,s -noThumb
// NOTE: verify with --size 0x360, not funcs.json's 0x350 - Ghidra's boundary
// excludes this function's own trailing literal pool.
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern int WlParam_SendSetAll(int command, void *req);
extern void *WlReq_MlmePowerMgt(void *p, int a, int b, int c);
extern void *WlReq_MlmeScan(void *a, int b, void *c, int d, void *e, int f, void *g, u16 h);
extern void FUN_022d1dbc(int code, int val, int zero);
extern int FUN_022d1878(int a);
extern void FUN_022d188c(int a);

// Request handler (API 0xa): scans one channel for a parent. Refused with
// WM_ERRCODE_ILLEGAL_STATE unless the state is IDLE, CLASS1 or SCAN, and with
// WM_ERRCODE_INVALID_PARAM for channel 0 or a channel that is not enabled.
// Coming from IDLE it first brings the WL driver into class 1 (parameters,
// WL request 0x0303, power management on). Then it runs MLME-SCAN and
// replies PARENT_NOT_FOUND, or PARENT_FOUND with the parent's WMBssDesc
// copied into the ARM9's scan buffer and its MAC, SSID, link level and game
// info in the reply.
//
// The MLME-SCAN confirm (`cf` below): result code at +0x4, the number of
// parents at +0x8, then the first parent's WMBssDesc at +0xa (length +0xa,
// rssi +0xc, bssid +0xe, ssidLength +0x14, ssid +0x16, channel +0x40,
// gameInfoLength +0x46, gameInfo +0x4a). Being 2 bytes off a word boundary it
// cannot be spelled as a struct holding a WMBssDesc.
void WMSP_StartScan(void *arg0)
{
    u8 sp[0x238];
    void *r4 = sp + 0x38;
    u16 channel;
    u16 maxChannelTime;
    WMStartScanReq *req = (WMStartScanReq *)arg0;
    WMStatus *status = wmspW.status;
    u16 state = status->state;

    if (state != WM_STATE_IDLE && state != WM_STATE_CLASS1 && state != WM_STATE_SCAN) {
        WMStartScanCallback *p = FUN_037d14bc();
        p->apiid = 0xa;
        p->errcode = WM_ERRCODE_ILLEGAL_STATE;
        p->state = WM_STATECODE_PARENT_NOT_FOUND;
        FUN_037d1464(p);
        return;
    }

    status->pInfoBuf = req->scanBuf;
    channel = req->channel;
    status->scan_channel = channel;
    maxChannelTime = req->maxChannelTime;

    FUN_037cb8b4(req->bssid, sp + 0x00, 6);

    {
        u16 v = *(u16 *)(sp + 0x00);
        if (v == 0xffff) {
            /* leave as-is */
        } else if (v & 1) {
            *(u16 *)(sp + 0x00) = v & ~1;
        }
    }

    if (channel == 0) {
        WMStartScanCallback *p = FUN_037d14bc();
        p->apiid = 0xa;
        p->errcode = WM_ERRCODE_INVALID_PARAM;
        p->state = WM_STATECODE_PARENT_NOT_FOUND;
        FUN_037d1464(p);
        return;
    }

    {
        u16 bits = status->enableChannel;
        u32 mask = 1u << channel;
        if (!(mask & bits)) {
            WMStartScanCallback *p = FUN_037d14bc();
            p->apiid = 0xa;
            p->errcode = WM_ERRCODE_INVALID_PARAM;
            p->state = WM_STATECODE_PARENT_NOT_FOUND;
            FUN_037d1464(p);
            return;
        }
    }

    status->mode = 2;

    {
        WlConfirm *m = FUN_022d0960(r4);
        u16 e = m->resultCode;
        if (e != 0) {
            FUN_022d1dbc(0x308, e, 0);
            return;
        }

        if (*(u16 *)((u8 *)m + 6) == 0x10) {
            if (!WlParam_SendSetAll(0xa, r4))
                return;

            {
                WlConfirm *m2 = FUN_022d08ec(r4);
                u16 e2 = m2->resultCode;
                if (e2 != 0) {
                    FUN_022d1dbc(0x303, e2, 0);
                    return;
                }
            }

            status->state = WM_STATE_CLASS1;

            {
                void *m3 = WlReq_MlmePowerMgt(r4, 1, 0, 1);
                u16 e3 = *(u16 *)((u8 *)m3 + 4);
                if (e3 != 0) {
                    FUN_022d1dbc(1, e3, 0);
                    return;
                }
            }

            status->pwrMgtMode = 1;
        }
    }

    status->state = WM_STATE_SCAN;

    FUN_037cb774(0xffff, sp + 0x16, 0x20);
    sp[0x06] = (u8)channel;
    FUN_037cb820(sp + 0x07, 0, 0xf);

    r4 = WlReq_MlmeScan(r4, 0x11e, sp + 0x00, 0, sp + 0x16, 1, sp + 0x06, maxChannelTime);

    if (*(u16 *)((u8 *)r4 + 4) != 0) {
        FUN_022d1dbc(2, *(u16 *)((u8 *)r4 + 4), 0);
        return;
    }

    WMStartScanCallback *r6 = FUN_037d14bc();
    if (*(u16 *)((u8 *)r4 + 8) == 0) {
        r6->apiid = 0xa;
        r6->errcode = WM_ERRCODE_SUCCESS;
        r6->state = WM_STATECODE_PARENT_NOT_FOUND;
        r6->channel = channel;
        r6->linkLevel = 0;
        goto finish;
    }

    FUN_037cb774(0, &status->pInfoBuf->gameInfo, sizeof(WMGameInfo));
    FUN_037cb8b4((u8 *)r4 + 0xa, status->pInfoBuf, *(u16 *)((u8 *)r4 + 0xa) << 1);

    r6->apiid = 0xa;
    r6->errcode = WM_ERRCODE_SUCCESS;
    r6->state = WM_STATECODE_PARENT_FOUND;
    r6->channel = *(u16 *)((u8 *)r4 + 0x40);

    {
        int t = FUN_022d1878(*(u16 *)((u8 *)r4 + 0xc) & 0xff);
        r6->linkLevel = WlRssi_ToLinkLevel(t);
        FUN_022d188c(t);
    }

    r6->ssidLength = *(u16 *)((u8 *)r4 + 0x14);
    FUN_037cb8b4((u8 *)r4 + 0xe, r6->macAddress, WM_SIZE_BSSID);
    FUN_037cb78c((u8 *)r4 + 0x16, r6->ssid, WM_SIZE_SSID);

    {
        u16 gameInfoLength = *(u16 *)((u8 *)r4 + 0x46);
        r6->gameInfoLength = gameInfoLength;

        if (gameInfoLength > 0x80) {
            r6->apiid = 0xa;
            r6->errcode = WM_ERRCODE_SUCCESS;
            r6->state = WM_STATECODE_PARENT_NOT_FOUND;
            r6->channel = channel;
            r6->linkLevel = 0;
            goto finish;
        }

        FUN_037cb774(0, &r6->gameInfo, sizeof(WMGameInfo));
        {
            u16 again = r6->gameInfoLength;
            FUN_037cb78c((u8 *)r4 + 0x4a, &r6->gameInfo, (again + 1) & ~1);
        }
    }

finish:
    FUN_037d1464(r6);
}
