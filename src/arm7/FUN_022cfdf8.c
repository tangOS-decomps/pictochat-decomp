// decomp: module=arm7 addr=0x022cfdf8 name=FUN_022cfdf8
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

extern void FUN_022ce1d8(WlRequest *req);

WlConfirm *FUN_022cfdf8(WlRequest *req, unsigned short pwrMgtMode, unsigned short wakeUp,
                        unsigned short receiveDtims)
{
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MLME_POWERMGT;
    req->length = 3;
    req->param[0] = pwrMgtMode;
    req->param[1] = wakeUp;
    req->param[2] = receiveDtims;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    FUN_022ce1d8(req);
    return cfm;
}
