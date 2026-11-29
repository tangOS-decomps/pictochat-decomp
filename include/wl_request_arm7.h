// Request blocks the ARM7 wireless driver hands to its firmware task.
#ifndef WL_REQUEST_ARM7_H
#define WL_REQUEST_ARM7_H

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
#define WL_REQ_PARAM_SET_ALL    0x0200

#endif
