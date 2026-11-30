// Request blocks the ARM7 wireless driver hands to its firmware task.
#ifndef WL_REQUEST_ARM7_H
#define WL_REQUEST_ARM7_H

#include "include/nds/types.h"

/* Header, then `length` halfwords of parameters; the confirm area follows the
 * parameters and starts with the echoed code and the confirm length. */
typedef struct WlRequest {
    unsigned short unk00[6];
    unsigned short code;            /* +0x0c */
    unsigned short length;          /* +0x0e, parameter halfwords */
    unsigned short param[1];        /* +0x10 */
} WlRequest;

typedef struct WlConfirm {
    unsigned short code;
    unsigned short length;
    unsigned short resultCode;
} WlConfirm;

/* The confirm area sits right after the request's parameters. */
#define WL_REQ_CONFIRM(req)     ((WlConfirm *)((WlRequest *)((unsigned short *)(req) + (req)->length))->param)

#define WL_REQ_MLME_POWERMGT    0x0001
#define WL_REQ_MLME_SCAN        0x0002
#define WL_REQ_MLME_JOIN        0x0003
#define WL_REQ_MLME_AUTH        0x0004
#define WL_REQ_MLME_DEAUTH      0x0005
#define WL_REQ_MLME_ASSOC       0x0006
#define WL_REQ_MLME_START       0x0009
#define WL_REQ_MLME_MEASCHAN    0x000a
#define WL_REQ_MA_DATA          0x0100
#define WL_REQ_MA_KEYDATA       0x0101
#define WL_REQ_MA_MP            0x0102
#define WL_REQ_MA_CLRDATA       0x0104
#define WL_REQ_PARAM_SET_ALL    0x0200
#define WL_REQ_PARAM_SET_LIFETIME 0x0211
#define WL_REQ_PARAM_SET_GAMEINFO 0x0245

// Code outside this image: fills in the request header (code, number of
// parameter halfwords), sends the request and returns its confirm.
WlConfirm *FUN_02303c94(WlRequest *req, u16 code, u16 length);

// One wrapper per parameterless request code (0x028x read a WL parameter,
// 0x030x are device control).
WlConfirm *FUN_022d0878(WlRequest *req);   // 0x0281
WlConfirm *FUN_022d0890(WlRequest *req);   // 0x0283
WlConfirm *FUN_022d08a8(WlRequest *req);   // 0x0284
WlConfirm *FUN_022d08bc(WlRequest *req);   // 0x0301
WlConfirm *FUN_022d08d4(WlRequest *req);   // 0x0302
WlConfirm *FUN_022d08ec(WlRequest *req);   // 0x0303
WlConfirm *FUN_022d0904(WlRequest *req);   // 0x0304
WlConfirm *FUN_022d0918(WlRequest *req);   // 0x0305
WlConfirm *FUN_022d0930(WlRequest *req);   // 0x0306
WlConfirm *FUN_022d0948(WlRequest *req);   // 0x0307
WlConfirm *FUN_022d0960(WlRequest *req);   // 0x0308

#endif
