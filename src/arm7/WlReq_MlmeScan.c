// decomp: module=arm7 addr=0x022cfe58 name=WlReq_MlmeScan
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlScanParam {
    unsigned short bssid[3];        /* +0x10 */
    unsigned short ssidLength;      /* +0x16 */
    unsigned short ssid[16];        /* +0x18 */
    unsigned short scanType;        /* +0x38 */
    unsigned short channelList[8];  /* +0x3a */
    unsigned short maxChannelTime;  /* +0x4a */
    unsigned short bssidMaskCount;  /* +0x4c */
} WlScanParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);
extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_MlmeScan(WlRequest *req, unsigned int bufSize, const void *bssid,
                        unsigned short ssidLength, const void *ssid, unsigned short scanType,
                        const void *channelList, unsigned short maxChannelTime)
{
    WlScanParam *param = (WlScanParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MLME_SCAN;
    req->length = sizeof(WlScanParam) / 2;
    FUN_037cb78c(bssid, param->bssid, 6);
    param->ssidLength = ssidLength;
    FUN_037cb78c(ssid, param->ssid, 0x20);
    param->scanType = scanType;
    FUN_037cb78c(channelList, param->channelList, 0x10);
    param->maxChannelTime = maxChannelTime;
    param->bssidMaskCount = 0;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = (unsigned short)((bufSize >> 1) - 0x2c);
    WlReq_Send(req);
    return cfm;
}
