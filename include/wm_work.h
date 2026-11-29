#ifndef WM_WORK_H
#define WM_WORK_H

// ARM9-side state of the wireless manager (WM) library: the work area the
// library keeps for itself, the status block it shares with the ARM7, and the
// internal helpers every WM_ call goes through.

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*WMCallbackFunc)(void *arg);

enum {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_OPERATING = 2,
    WM_ERRCODE_ILLEGAL_STATE = 3,
    WM_ERRCODE_WM_DISABLE = 4,
    WM_ERRCODE_NO_DATASET = 5,
    WM_ERRCODE_INVALID_PARAM = 6,
    WM_ERRCODE_NO_CHILD = 7,
    WM_ERRCODE_FIFO_ERROR = 8
};

enum {
    WM_STATE_READY = 0,
    WM_STATE_STOP = 1,
    WM_STATE_IDLE = 2,
    WM_STATE_CLASS1 = 3,
    WM_STATE_TESTMODE = 4,
    WM_STATE_SCAN = 5,
    WM_STATE_CONNECT = 6,
    WM_STATE_PARENT = 7,
    WM_STATE_CHILD = 8,
    WM_STATE_MP_PARENT = 9,
    WM_STATE_MP_CHILD = 10,
    WM_STATE_DCF_CHILD = 11
};

enum {
    WM_STATECODE_PORT_INIT = 25
};

enum {
    WM_APIID_INITIALIZE = 0,
    WM_APIID_SET_P_PARAM = 7,
    WM_APIID_PORT_RECV = 0x82
};

// Status block shared with the ARM7. Only the fields this code reads are
// named; the ARM7 writes it, so every read is preceded by a cache invalidate.
typedef struct WMStatus {
    u16 state;              // 0x000
    u8 unk_002[0xa];
    u32 mp_flag;            // 0x00c
    u8 unk_010[0x2c];
    u16 mp_maxSendSize;     // 0x03c
    u16 mp_maxRecvSize;     // 0x03e
    u8 unk_040[0x7c];
    u16 linkLevel;          // 0x0bc
    u8 unk_0be[0x3a];
    u16 maxEntry;           // 0x0f8
    u8 unk_0fa[0x88];
    u16 child_bitmap;       // 0x182
    u8 unk_184[4];
    u16 aid;                // 0x188
} WMStatus;

typedef struct WMArm9Buf {
    void *WM7;                          // 0x000
    WMStatus *status;                   // 0x004
    void *indbuf;                       // 0x008
    void *fifo9to7;                     // 0x00c
    void *fifo7to9;                     // 0x010
    u16 dmaNo;                          // 0x014
    u16 scanOnlyFlag;                   // 0x016
    WMCallbackFunc callbackTable[45];   // 0x018
    WMCallbackFunc portCallbackTable[16];   // 0x0cc
    void *portCallbackArgument[16];     // 0x10c
} WMArm9Buf;

// Passed to a port callback when it is installed and on every receive.
typedef struct WMPortRecvCallback {
    u16 apiid;
    u16 errcode;
    u16 state;
    u16 port;
    void *recvBuf;
    void *data;
    u16 length;
    u16 aid;
    u8 macAddress[6];
    u16 seqNo;
    void *arg;
    u16 myAid;                  // 0x20
    u16 connectedAidBitmap;     // 0x22
    u8 unk_24[0x20];
} WMPortRecvCallback;

// Internal helpers that live below this lane's range (still placeholder names).
WMArm9Buf *FUN_0232c4d0(void);                  // returns the WM work area
int FUN_0232c4dc(void);                         // nonzero until WM is initialised
int FUN_0232c520(int paramNum, ...);            // state check against a list
void FUN_0232c3bc(int apiid, WMCallbackFunc callback);
int FUN_0232c408(int apiid, int paramNum, ...); // posts a command to the ARM7
int FUN_0232c210(void *wmSysBuf, int dmaNo);
void FUN_0232c884(void);
u16 FUN_0232c85c(void);                        // connected AID bitmap
u16 FUN_0232c838(void);                        // own AID

// WM functions in this lane's range.
int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags);

void DC_InvalidateRange(void *start, u32 size);
void DC_StoreRange(void *start, u32 size);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

#ifdef __cplusplus
}
#endif

#endif // WM_WORK_H
