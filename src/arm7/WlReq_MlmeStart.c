// decomp: module=arm7 addr=0x022d00fc name=WlReq_MlmeStart
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlStartParam {
    unsigned short ssidLength;          /* +0x10 */
    unsigned short ssid[16];            /* +0x12 */
    unsigned short beaconPeriod;        /* +0x32 */
    unsigned short dtimPeriod;          /* +0x34 */
    unsigned short channel;             /* +0x36 */
    unsigned short basicRateSet;        /* +0x38 */
    unsigned short supportedRateSet;    /* +0x3a */
    unsigned short gameInfoLength;      /* +0x3c */
    unsigned short gameInfo[1];         /* +0x3e */
} WlStartParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);
extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_MlmeStart(WlRequest *req, unsigned short ssidLength, const void *ssid,
                        unsigned short beaconPeriod, unsigned short dtimPeriod,
                        unsigned short channel, unsigned short basicRateSet,
                        unsigned short supportedRateSet, unsigned short gameInfoLength,
                        const void *gameInfo)
{
    WlStartParam *param = (WlStartParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MLME_START;
    req->length = 0x17 + (gameInfoLength + 1) / 2;
    param->ssidLength = ssidLength;
    FUN_037cb78c(ssid, param->ssid, 0x20);
    param->beaconPeriod = beaconPeriod;
    param->dtimPeriod = dtimPeriod;
    param->channel = channel;
    param->basicRateSet = basicRateSet;
    param->supportedRateSet = supportedRateSet;
    param->gameInfoLength = gameInfoLength;
    FUN_037cb78c(gameInfo, param->gameInfo, gameInfoLength);

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
