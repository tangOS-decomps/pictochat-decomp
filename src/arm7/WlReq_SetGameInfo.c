// decomp: module=arm7 addr=0x022d07f4 name=WlReq_SetGameInfo
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlGameInfoParam {
    unsigned short gameInfoLength;      /* +0x10 */
    unsigned short gameInfo[1];         /* +0x12 */
} WlGameInfoParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);
extern void WlReq_Send(WlRequest *req);

WlConfirm *WlReq_SetGameInfo(WlRequest *req, unsigned short gameInfoLength, const void *gameInfo)
{
    WlGameInfoParam *param = (WlGameInfoParam *)req->param;
    WlConfirm *cfm;

    req->unk00[0] = 0;
    req->unk00[1] = 0;
    req->unk00[2] = 0;
    req->unk00[3] = 0;
    req->unk00[4] = 0;
    req->unk00[5] = 0;
    req->code = WL_REQ_PARAM_SET_GAMEINFO;
    req->length = 1 + (gameInfoLength + 1) / 2;
    param->gameInfoLength = gameInfoLength;
    FUN_037cb78c(gameInfo, param->gameInfo, gameInfoLength);

    cfm = WL_REQ_CONFIRM(req);
    cfm->code = req->code;
    cfm->length = 1;
    WlReq_Send(req);
    return cfm;
}
