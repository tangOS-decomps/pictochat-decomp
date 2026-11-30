// decomp: module=arm7 addr=0x022d5da0 name=WMSP_AutoDeAuth
// flags: -O4,s -noThumb
//
// API 0x22: sends a deauthentication (reason 0x13) to the station whose MAC
// address follows the request word. A busy reply (7 or 0xc) is retried once;
// the result goes back with firmware command 5 on failure.
#include "include/os_wram_arm7.h"

typedef struct Req {
    unsigned short apiid;
    unsigned short pad;
    unsigned char macAdrs[6];   /* +0x4 */
} Req;

typedef struct WlResult {
    unsigned short pad[2];
    unsigned short code;        /* +0x4 */
} WlResult;

typedef struct Ind {
    unsigned short apiid;
    unsigned short errcode;
    unsigned short wlCmdID;
    unsigned short wlResult;
} Ind;

extern WlResult *WlReq_MlmeDeauth(void *buf, unsigned short *mac, unsigned short reason);

void WMSP_AutoDeAuth(Req *req)
{
    unsigned short mac[4];
    unsigned char buf[0x200];
    WlResult *res;
    Ind *ind;
    int i;

    FUN_037cb8b4(req->macAdrs, mac, 6);
    for (i = 0; i < 2; i++) {
        res = WlReq_MlmeDeauth(buf, mac, 0x13);
        if (res->code == 0) {
            break;
        }
        if (res->code != 7 && res->code != 0xc) {
            break;
        }
    }

    ind = (Ind *)FUN_037d14bc();
    ind->apiid = 0x22;
    if (res->code == 0) {
        ind->errcode = 0;
    } else {
        ind->errcode = 1;
        ind->wlCmdID = 5;
        ind->wlResult = res->code;
    }
    FUN_037d1464(ind);
}
