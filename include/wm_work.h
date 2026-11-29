#ifndef WM_WORK_H
#define WM_WORK_H

// ARM9-side state of the wireless manager (WM) library: the work area the
// library keeps for itself, the status block it shares with the ARM7, and the
// internal helpers every WM_ call goes through.

#include "include/nds/types.h"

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
    WM_APIID_RESET = 1,
    WM_APIID_END = 2,
    WM_APIID_SET_P_PARAM = 7,
    WM_APIID_START_PARENT = 8,
    WM_APIID_END_PARENT = 9,
    WM_APIID_START_SCAN = 10,
    WM_APIID_END_SCAN = 11,
    WM_APIID_START_CONNECT = 12,
    WM_APIID_DISCONNECT = 13,
    WM_APIID_START_MP = 14,
    WM_APIID_SET_MP_DATA = 15,
    WM_APIID_END_MP = 16,
    WM_APIID_SET_GAMEINFO = 24,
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
    u8 unk_040[0x3c];
    u16 *mp_sendBuf;        // 0x07c
    u8 unk_080[6];
    u16 unk_086;
    u8 unk_088[0x14];
    u16 mp_ignoreSizePrecheckMode;  // 0x09c
    u8 unk_09e[0x1e];
    u16 linkLevel;          // 0x0bc
    u8 unk_0be[8];
    u16 unk_0c6;
    u8 unk_0c8[0x30];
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
    u32 connectedAidBitmap;             // 0x14c
    u16 myAid;                          // 0x150
} WMArm9Buf;

typedef struct WMParentParam {
    void *userGameInfo;         // 0x00
    u16 userGameInfoLength;     // 0x04
    u16 padding;
    u32 ggid;                   // 0x08
    u16 tgid;                   // 0x0c
    u16 entryFlag;
    u16 maxEntry;               // 0x10
    u16 multiBootFlag;
    u16 KS_Flag;                // 0x14
    u16 CS_Flag;
    u16 beaconPeriod;           // 0x18
    u16 rsv1[4];
    u16 rsv2[8];
    u16 channel;                // 0x32
    u16 parentMaxSize;          // 0x34
    u16 childMaxSize;           // 0x36
    u16 rsv[4];
} WMParentParam;

typedef struct WMBssDesc {
    u16 length;                 // in halfwords
} WMBssDesc;

typedef struct WMScanParam {
    WMBssDesc *scanBuf;         // 0x00
    u16 channel;                // 0x04
    u16 maxChannelTime;         // 0x06
    u8 bssid[6];                // 0x08
} WMScanParam;

// Per-call overrides of the MP parameters; mask says which fields apply.
enum {
    WM_MP_PARAM_MIN_FREQUENCY = 0x0001,
    WM_MP_PARAM_FREQUENCY = 0x0002,
    WM_MP_PARAM_MAX_FREQUENCY = 0x0004,
    WM_MP_PARAM_DEFAULT_RETRY_COUNT = 0x0200,
    WM_MP_PARAM_MIN_POLL_BMP_MODE = 0x0400,
    WM_MP_PARAM_SINGLE_PACKET_MODE = 0x0800,
    WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE = 0x1000
};

typedef struct WMMPTmpParam {
    u32 mask;
    u16 minFrequency;
    u16 frequency;
    u16 maxFrequency;
    u16 defaultRetryCount;
    u8 minPollBmpMode;
    u8 singlePacketMode;
    u8 ignoreFatalErrorMode;
    u8 padding;
} WMMPTmpParam;

// Requests posted straight into the ARM7 command FIFO.
typedef struct WMStartScanReq {
    u16 apiid;
    u16 channel;
    WMBssDesc *scanBuf;
    u16 maxChannelTime;
    u8 bssid[6];
} WMStartScanReq;

typedef struct WMStartConnectReq {
    u16 apiid;
    const WMBssDesc *pInfo;
    u8 ssid[24];
    u32 powerSave;
    u16 reserved;
    u16 authMode;
} WMStartConnectReq;

typedef struct WMStartMPReq {
    u16 apiid;
    u32 *recvBuf;
    u32 recvBufSize;            // in halfwords
    u32 *sendBuf;
    u32 sendBufSize;
    u8 param[0x1c];
    WMMPTmpParam tmpParam;
} WMStartMPReq;

// What a WMCallbackFunc is handed. Every result starts with the API id and the
// WM_ERRCODE_*; the API-specific results below extend it. Only the fields
// this code reads are modelled past the common head.
typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

// WM_StartParent indications: a child joined or left.
typedef struct WMStartParentCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;                  // 0x08: WM_STATECODE_*
    u8 macAddress[6];           // 0x0a: the child
    u16 aid;                    // 0x10: the child's AID
} WMStartParentCallback;

// WM_StartScan results: one per beacon found.
typedef struct WMStartScanCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;                  // 0x08: WM_STATECODE_*
    u8 macAddress[6];           // 0x0a: the parent that sent the beacon
    u16 channel;                // 0x10
    u16 linkLevel;              // 0x12
} WMStartScanCallback;

// WM_StartConnect results and the child-side indications after it.
typedef struct WMStartConnectCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;                  // 0x08: WM_STATECODE_*
    u16 aid;                    // 0x0a: our AID once connected
} WMStartConnectCallback;

// WM_StartMP results and MP indications.
typedef struct WMStartMPCallback {
    u16 apiid;
    u16 errcode;
    u16 state;                  // 0x04: WM_STATECODE_*
} WMStartMPCallback;

// WM_SetMPDataToPortEx completion: the send it reports and the arg it was given.
typedef struct WMPortSendCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;                  // 0x08
    u16 port;                   // 0x0a
    u16 destBitmap;             // 0x0c
    u16 restBitmap;             // 0x0e
    u16 sentBitmap;             // 0x10
    u16 rsv;
    const u16 *data;            // 0x14: the buffer that was sent
    u16 length;                 // 0x18
    u16 seqNo;                  // 0x1a
    WMCallbackFunc callback;    // 0x1c
    void *arg;                  // 0x20
} WMPortSendCallback;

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
WMArm9Buf *WMi_GetSystemWork(void);                  // returns the WM work area
void WMi_SetCallbackTable(int apiid, WMCallbackFunc callback);
int WMi_SendCommand(int apiid, u16 paramNum, ...); // posts a command to the ARM7
int WM_Init(void *wmSysBuf, u16 dmaNo);
void WMi_RegisterExitCallback(void);
u16 WM_GetConnectedAIDs(void);                        // connected AID bitmap
u16 WM_GetAID(void);                        // own AID
int WMi_SendCommandDirect(const void *req, u32 size);   // posts a request record to the ARM7

// WM functions in this lane's range.
int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags);
int WmCheckParentParameter(const WMParentParam *param);
int WMi_StartParentEx(WMCallbackFunc callback, u32 powerSave);
int WM_GetMPSendBufferSize(void);
int WM_GetMPReceiveBufferSize(void);
int WMi_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf,
                  u16 sendBufSize, const WMMPTmpParam *tmpParam);


#ifdef __cplusplus
}
#endif

#endif // WM_WORK_H
