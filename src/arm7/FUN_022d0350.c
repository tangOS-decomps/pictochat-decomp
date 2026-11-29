// decomp: module=arm7 addr=0x022d0350 name=FUN_022d0350
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

/* Eight halfword settings, then the frame pointer. */
typedef struct WlMpParam {
    unsigned short setting[8];          /* +0x10 */
    void *data;                         /* +0x20 */
} WlMpParam;

extern void WlReq_Send(WlRequest *req);

WlConfirm *FUN_022d0350(WlRequest *req, unsigned short s0, unsigned short s1, unsigned short s2,
                        unsigned short s3, unsigned short s4, unsigned short s5,
                        unsigned short s6, unsigned short s7, void *data)
{
    WlMpParam *param = (WlMpParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MA_MP;
    req->length = sizeof(WlMpParam) / 2;
    param->setting[0] = s0;
    param->setting[1] = s1;
    param->setting[2] = s2;
    param->setting[3] = s3;
    param->setting[4] = s4;
    param->setting[5] = s5;
    param->setting[6] = s6;
    param->setting[7] = s7;
    param->data = data;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
