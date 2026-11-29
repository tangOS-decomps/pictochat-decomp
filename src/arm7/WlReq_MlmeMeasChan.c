// decomp: module=arm7 addr=0x022d01bc name=WlReq_MlmeMeasChan
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlMeasChanParam {
    unsigned short reserved;            /* +0x10 */
    unsigned short ccaMode;             /* +0x12 */
    unsigned short edThreshold;         /* +0x14 */
    unsigned short measureTime;         /* +0x16 */
    unsigned short channelList[8];      /* +0x18 */
} WlMeasChanParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);
extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_MlmeMeasChan(WlRequest *req, unsigned short ccaMode, unsigned short edThreshold,
                        unsigned short measureTime, const void *channelList)
{
    WlMeasChanParam *param = (WlMeasChanParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MLME_MEASCHAN;
    req->length = sizeof(WlMeasChanParam) / 2;
    param->reserved = 0;
    param->ccaMode = ccaMode;
    param->edThreshold = edThreshold;
    param->measureTime = measureTime;
    FUN_037cb78c(channelList, param->channelList, 0x10);

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 0x12;
    WlReq_Send(req);
    return cfm;
}
