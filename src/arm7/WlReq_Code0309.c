// decomp: module=arm7 addr=0x022d0974 name=WlReq_Code0309
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_Code0309(WlRequest *req, unsigned short a, unsigned short b, unsigned short c,
                        unsigned short d)
{
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = 0x309;
    req->length = 4;
    req->param[0] = a;
    req->param[1] = b;
    req->param[2] = c;
    req->param[3] = d;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
