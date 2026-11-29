// decomp: module=arm7 addr=0x022d6414 name=WMSP_SetMPParameter
// flags: -noThumb
#include "include/nitro/wm/wm_sp.h"

// API 0x23: applies the MP parameter block that follows the request word and
// replies with the result code and the parameters as they were before.

#define WM_APIID_SET_MP_PARAMETER 0x23

extern void *FUN_037d14bc(void);
extern void FUN_037d1464(void *msg);
extern void FUN_037cb8b4(const void *src, void *dst, unsigned int len);

void WMSP_SetMPParameter(void *msg)
{
    WMSetMPParameterReq *req = (WMSetMPParameterReq *)msg;
    WMMPParam oldParam;
    int status = WMSP_SetMPParameterCore(&req->param, &oldParam);
    WMSetMPParameterCallback *reply = (WMSetMPParameterCallback *)FUN_037d14bc();

    reply->apiid = WM_APIID_SET_MP_PARAMETER;
    reply->errcode = status;
    reply->mask = req->param.mask;
    FUN_037cb8b4(&oldParam, &reply->oldParam, sizeof(WMMPParam));
    FUN_037d1464(reply);
}
