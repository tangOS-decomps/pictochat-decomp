// decomp: module=arm7 addr=0x022d061c name=WlReq_SetLifeTime
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_SetLifeTime(WlRequest *req, unsigned short a, unsigned short b, unsigned short c)
{
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_PARAM_SET_LIFETIME;
    req->length = 3;
    req->param[0] = a;
    req->param[1] = b;
    req->param[2] = c;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
