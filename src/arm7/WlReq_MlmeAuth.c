// decomp: module=arm7 addr=0x022cff88 name=WlReq_MlmeAuth
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlAuthParam {
    unsigned short peerMacAddress[3];   /* +0x10 */
    unsigned short algorithm;           /* +0x16 */
    unsigned short timeout;             /* +0x18 */
} WlAuthParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);
extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_MlmeAuth(WlRequest *req, const void *peerMacAddress, unsigned short algorithm,
                        unsigned short timeout)
{
    WlAuthParam *param = (WlAuthParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MLME_AUTH;
    req->length = sizeof(WlAuthParam) / 2;
    FUN_037cb78c(peerMacAddress, param->peerMacAddress, 6);
    param->algorithm = algorithm;
    param->timeout = timeout;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 6;
    WlReq_Send(req);
    return cfm;
}
