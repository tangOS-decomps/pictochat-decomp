#ifndef WM_WORK_H
#define WM_WORK_H

// ARM9-side state of the wireless manager (WM) library: the work area the
// library keeps for itself, the status block it shares with the ARM7, and the
// internal helpers every WM_ call goes through.

#include "include/nds/types.h"
#include "include/os_thread.h"
#include "include/os_tick.h"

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
    WM_STATECODE_PARENT_NOT_FOUND = 4,
    WM_STATECODE_PARENT_FOUND = 5,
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

// One queued MP port send (WM_SetMPDataToPortEx), kept by the ARM7 in the
// status block. Entries are chained by index; 0xffff ends a chain.
#define WM_SEND_QUEUE_NUM 32
#define WM_SEND_QUEUE_END 0xffff
#define WM_PRIORITY_LEVEL 4

typedef struct WMPortSendQueueData {
    u16 next;                   // 0x00: next entry index
    u16 port;                   // 0x02
    u16 destBitmap;             // 0x04: AIDs asked for
    u16 restBitmap;             // 0x06: AIDs still to reach
    u16 sentBitmap;             // 0x08: AIDs reached so far
    u16 sendingBitmap;          // 0x0a: AIDs the current exchange went to
    u16 padding;                // 0x0c
    u16 size;                   // 0x0e: bytes
    u16 seqNo;                  // 0x10
    u16 retryCount;             // 0x12
    const u16 *data;            // 0x14
    WMCallbackFunc callback;    // 0x18
    void *arg;                  // 0x1c
} WMPortSendQueueData;

typedef struct WMPortSendQueue {
    u16 head;
    u16 tail;
} WMPortSendQueue;

#define WM_SIZE_BSSID 6
#define WM_SIZE_SSID 32
#define WM_SIZE_USER_GAMEINFO 112
#define WM_SIZE_WEPKEY 80
#define WM_NUM_MAX_CHILD 15
#define WM_NUM_PORT 16

// The game information a parent puts in its beacons.
typedef struct WMGameInfo {
    u16 magicNumber;            // 0x00
    u8 ver;                     // 0x02
    u8 platform;                // 0x03
    u32 ggid;                   // 0x04
    u16 tgid;                   // 0x08
    u8 userGameInfoLength;      // 0x0a
    u8 attribute;               // 0x0b
    u16 parentMaxSize;          // 0x0c
    u16 childMaxSize;           // 0x0e
    u8 userGameInfo[WM_SIZE_USER_GAMEINFO];    // 0x10
} WMGameInfo;

// One parent found by a scan.
typedef struct WMBssDesc {
    u16 length;                 // 0x00: in halfwords
    u16 rssi;                   // 0x02
    u8 bssid[WM_SIZE_BSSID];    // 0x04
    u16 ssidLength;             // 0x0a
    u8 ssid[WM_SIZE_SSID];      // 0x0c
    u16 capaInfo;               // 0x2c
    struct {
        u16 basic;
        u16 support;
    } rateSet;                  // 0x2e
    u16 beaconPeriod;           // 0x32
    u16 dtimPeriod;             // 0x34
    u16 channel;                // 0x36
    u16 cfpPeriod;              // 0x38
    u16 cfpMaxDuration;         // 0x3a
    u16 gameInfoLength;         // 0x3c
    u16 otherElementCount;      // 0x3e
    WMGameInfo gameInfo;        // 0x40
} WMBssDesc;

// What a parent advertises (WM_SetParentParameter, WM_SetGameInfo).
typedef struct WMParentParam {
    void *userGameInfo;         // 0x00
    u16 userGameInfoLength;     // 0x04
    u16 padding;                // 0x06
    u32 ggid;                   // 0x08
    u16 tgid;                   // 0x0c
    u16 entryFlag;              // 0x0e: children may join
    u16 maxEntry;               // 0x10
    u16 multiBootFlag;          // 0x12
    u16 KS_Flag;                // 0x14
    u16 CS_Flag;                // 0x16
    u16 beaconPeriod;           // 0x18
    u16 rsv1[4];                // 0x1a
    u16 rsv2[8];                // 0x22
    u16 channel;                // 0x32
    u16 parentMaxSize;          // 0x34
    u16 childMaxSize;           // 0x36
    u16 rsv[4];
} WMParentParam;

// Status block shared with the ARM7. The ARM7 writes it, so every read on the
// ARM9 is preceded by a cache invalidate.
typedef struct WMStatus {
    u16 state;              // 0x000: WM_STATE_*
    u16 BusyApiid;          // 0x002
    BOOL apiBusy;           // 0x004
    BOOL scan_continue;     // 0x008
    u32 mp_flag;            // 0x00c: MP running
    BOOL dcf_flag;          // 0x010
    BOOL ks_flag;           // 0x014
    BOOL dcf_sendFlag;      // 0x018
    BOOL VSyncFlag;         // 0x01c
    u8 wlVersion[8];        // 0x020
    u16 macVersion;         // 0x028
    u16 rfVersion;          // 0x02a
    u16 bbpVersion[2];      // 0x02c
    u16 mp_parentSize;      // 0x030: MP data bytes per parent frame
    u16 mp_childSize;       // 0x032: MP data bytes per child frame
    u16 mp_parentMaxSize;   // 0x034
    u16 mp_childMaxSize;    // 0x036
    u16 mp_sendSize;        // 0x038
    u16 mp_recvSize;        // 0x03a
    u16 mp_maxSendSize;     // 0x03c
    u16 mp_maxRecvSize;     // 0x03e
    u16 mp_parentVCount;    // 0x040: V-alarm line
    u16 mp_childVCount;     // 0x042
    u16 mp_parentInterval;  // 0x044: microseconds
    u16 mp_childInterval;   // 0x046: microseconds
    OSTick mp_parentIntervalTick;   // 0x048: the same in ticks
    OSTick mp_childIntervalTick;    // 0x050
    u16 mp_minFreq;         // 0x058
    u16 mp_freq;            // 0x05a
    u16 mp_maxFreq;         // 0x05c
    u16 mp_vsyncOrderedFlag;    // 0x05e
    u16 mp_vsyncFlag;       // 0x060
    s16 mp_count;           // 0x062
    s16 mp_limitCount;      // 0x064
    u16 mp_resumeFlag;      // 0x066
    u16 mp_prevPollBitmap;  // 0x068
    u16 mp_prevWmHeader;    // 0x06a
    u16 mp_prevTxop;        // 0x06c
    u16 mp_prevDataLength;  // 0x06e
    u16 mp_recvBufSel;      // 0x070
    u16 mp_recvBufSize;     // 0x072
    void *mp_recvBuf[2];    // 0x074
    u16 *mp_sendBuf;        // 0x07c
    u16 mp_sendBufSize;     // 0x080
    u16 mp_ackTime;         // 0x082
    u16 mp_waitAckFlag;     // 0x084
    u16 mp_readyBitmap;     // 0x086: AIDs ready for MP
    u16 mp_newFrameFlag;    // 0x088
    u16 mp_setDataFlag;     // 0x08a
    u16 mp_sentDataFlag;    // 0x08c
    u16 mp_bufferEmptyFlag; // 0x08e
    u16 mp_isPolledFlag;    // 0x090
    u16 mp_minPollBmpMode;  // 0x092
    u16 mp_singlePacketMode;    // 0x094
    u16 mp_fixFreqMode;     // 0x096
    u16 mp_defaultRetryCount;   // 0x098
    u16 mp_ignoreFatalErrorMode;    // 0x09a
    u16 mp_ignoreSizePrecheckMode;  // 0x09c
    u16 mp_pingFlag;        // 0x09e
    u16 mp_pingCounter;     // 0x0a0
    u8 dcf_destAdr[WM_SIZE_BSSID];  // 0x0a2
    const void *dcf_sendData;   // 0x0a8
    u16 dcf_sendSize;       // 0x0ac
    u16 dcf_recvBufSel;     // 0x0ae
    void *dcf_recvBuf[2];   // 0x0b0: two halves of the receive buffer
    u16 dcf_recvBufSize;    // 0x0b8
    u16 curr_tgid;          // 0x0ba
    u16 linkLevel;          // 0x0bc
    u16 minRssi;            // 0x0be
    u16 rssiCounter;        // 0x0c0
    u16 beaconIndicateFlag; // 0x0c2
    u16 wepKeyId;           // 0x0c4
    u16 pwrMgtMode;         // 0x0c6: a child may only start MP while this is 1
    u32 miscFlags;          // 0x0c8: the flags WMSP_InitStatus was given
    u16 VSyncBitmap;        // 0x0cc
    u16 valarm_queuedFlag;  // 0x0ce: a V-alarm MP request is waiting
    u32 v_tsf;              // 0x0d0
    u32 v_tsf_bak;          // 0x0d4
    u32 v_remain;           // 0x0d8
    u16 v_count;            // 0x0dc
    u16 reserved_d;         // 0x0de
    u8 MacAddress[WM_SIZE_BSSID];   // 0x0e0: this console's MAC
    u16 mode;               // 0x0e6
    WMParentParam pparam;   // 0x0e8
    u8 childMacAddress[WM_NUM_MAX_CHILD][WM_SIZE_BSSID]; // 0x128: per AID 1..15
    u16 child_bitmap;       // 0x182: AIDs of the connected children
    WMBssDesc *pInfoBuf;    // 0x184
    u16 aid;                // 0x188: own AID, 0 for the parent
    u8 parentMacAddress[WM_SIZE_BSSID]; // 0x18a
    u16 scan_channel;       // 0x190
    u8 reserved_e[4];       // 0x192
    u16 wepMode;            // 0x196
    BOOL wep_flag;          // 0x198
    u16 wepKey[WM_SIZE_WEPKEY / sizeof(u16)];  // 0x19c
    u16 rate;               // 0x1ec
    u16 preamble;           // 0x1ee
    u16 tmptt;              // 0x1f0
    u16 retryLimit;         // 0x1f2
    u16 enableChannel;      // 0x1f4: bit per usable channel
    u16 allowedChannel;     // 0x1f6
    u16 portSeqNo[WM_NUM_PORT][8];  // 0x1f8: per AID, the last sequence number seen on each port
    WMPortSendQueueData sendQueueData[WM_SEND_QUEUE_NUM];  // 0x2f8
    WMPortSendQueue sendQueueFreeList;  // 0x6f8
    WMPortSendQueue sendQueue[WM_PRIORITY_LEVEL];   // 0x6fc: waiting for an MP exchange
    WMPortSendQueue readyQueue[WM_PRIORITY_LEVEL];  // 0x70c: kept for another try
    OSMutex sendQueueMutex; // 0x71c
    BOOL sendQueueInUse;    // 0x734
    OSTick mp_lastRecvTick[16]; // 0x738: per AID
    OSTick mp_lifeTimeTick; // 0x7b8
    u16 mp_current_minFreq; // 0x7c0: the values MP is running with
    u16 mp_current_freq;    // 0x7c2
    u16 mp_current_maxFreq; // 0x7c4
    u16 mp_current_minPollBmpMode;  // 0x7c6
    u16 mp_current_singlePacketMode;    // 0x7c8
    u16 mp_current_defaultRetryCount;   // 0x7ca
    u16 mp_current_ignoreFatalErrorMode;    // 0x7cc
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
    u16 ssidLength;             // 0x14
    u8 ssid[WM_SIZE_SSID];      // 0x16
    u16 gameInfoLength;         // 0x36
    WMGameInfo gameInfo;        // 0x38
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
    u16 maxSendDataSize;        // 0x24
    u16 maxRecvDataSize;        // 0x26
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

// Static in the SDK's WM library, here with a symbol of its own.
int WmCheckParentParameter(const WMParentParam *param);

#ifdef __cplusplus
}
#endif

#endif // WM_WORK_H
