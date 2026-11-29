// decomp: module=arm7 addr=0x022d02e8 name=WlReq_MaKeyData
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlKeyDataParam {
    unsigned short length;              /* +0x10 */
    unsigned short wmHeader;            /* +0x12 */
    void *keyData;                      /* +0x14 */
} WlKeyDataParam;

extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_MaKeyData(WlRequest *req, unsigned short length, unsigned short wmHeader,
                        void *keyData)
{
    WlKeyDataParam *param = (WlKeyDataParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_MA_KEYDATA;
    req->length = sizeof(WlKeyDataParam) / 2;
    param->length = length;
    param->wmHeader = wmHeader;
    param->keyData = keyData;

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
