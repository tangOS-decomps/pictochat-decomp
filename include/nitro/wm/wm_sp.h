#ifndef NITRO_WM_WM_SP_H
#define NITRO_WM_WM_SP_H

// NitroSDK wm_sp: the ARM7 half of the wireless manager. It takes the API
// requests the ARM9 WM library posts over the PXI FIFO, drives the WL driver
// for them and keeps the status block (WMStatus) both CPUs read.

#include "include/nds/types.h"
#include "include/wm_work.h"
#include "include/os_alloc.h"
#include "include/os_message.h"

#ifdef __cplusplus
extern "C" {
#endif

// WMMPParam.mask bits: which fields a WM_SetMPParameter call sets.
#define WM_MP_PARAM_MIN_FREQUENCY       0x0001
#define WM_MP_PARAM_FREQUENCY           0x0002
#define WM_MP_PARAM_MAX_FREQUENCY       0x0004
#define WM_MP_PARAM_PARENT_SIZE         0x0008
#define WM_MP_PARAM_CHILD_SIZE          0x0010
#define WM_MP_PARAM_PARENT_INTERVAL     0x0020
#define WM_MP_PARAM_CHILD_INTERVAL      0x0040
#define WM_MP_PARAM_PARENT_VCOUNT       0x0080
#define WM_MP_PARAM_CHILD_VCOUNT        0x0100
#define WM_MP_PARAM_DEFAULT_RETRY_COUNT 0x0200
#define WM_MP_PARAM_MIN_POLL_BMP_MODE   0x0400
#define WM_MP_PARAM_SINGLE_PACKET_MODE  0x0800
#define WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE 0x1000
#define WM_MP_PARAM_IGNORE_SIZE_PRECHECK_MODE 0x2000
#define WM_MP_PARAM_MASK                0x3fff
#define WM_MP_PARAM_MUST_SET_BEFORE_MP  0x2c00

// One entry of WMArm7Buf.requestBuf: an API request block. Bit 15 of the id
// word marks the slot free; FUN_022ce718 hands out a free one.
#define WM_REQUEST_SLOT_NUM 32
#define WM_REQUEST_SLOT_FREE 0x8000
typedef struct WMRequestSlot {
    u32 apiid;                      // 0x00
    u32 arg[3];                     // 0x04
} WMRequestSlot;

typedef struct WMMPParam {
    u32 mask;                       /* 0x00 */
    u16 minFrequency;               /* 0x04 */
    u16 frequency;                  /* 0x06 */
    u16 maxFrequency;               /* 0x08 */
    u16 parentSize;                 /* 0x0a */
    u16 childSize;                  /* 0x0c */
    u16 parentInterval;             /* 0x0e */
    u16 childInterval;              /* 0x10 */
    u16 parentVCount;               /* 0x12 */
    u16 childVCount;                /* 0x14 */
    u16 defaultRetryCount;          /* 0x16 */
    u8 minPollBmpMode;              /* 0x18 */
    u8 singlePacketMode;            /* 0x19 */
    u8 ignoreFatalErrorMode;        /* 0x1a */
    u8 ignoreSizePrecheckMode;      /* 0x1b */
} WMMPParam;

// API 0x23 request: the parameter block follows the API id word.
typedef struct WMSetMPParameterReq {
    u16 apiid;
    u16 padding;
    WMMPParam param;                /* 0x04 */
} WMSetMPParameterReq;

// API 0x23 reply: the mask that was asked for and the parameters as they were.
typedef struct WMSetMPParameterCallback {
    u16 apiid;
    u16 errcode;
    u32 mask;                       /* 0x04 */
    WMMPParam oldParam;             /* 0x08 */
} WMSetMPParameterCallback;

// The block the ARM9 WM library sets aside for the ARM7 and hands over in the
// Initialize/Enable request.
typedef struct WMArm7Buf {
    WMStatus *status;               // 0x000
    u8 reserved_a[4];               // 0x004
    u32 *fifo7to9;                  // 0x008: where replies to the ARM9 are built
    u8 reserved_b[4];               // 0x00c
    WMBssDesc connectPInfo;         // 0x010: the parent connected to
    WMRequestSlot requestBuf[WM_REQUEST_SLOT_NUM];  // 0x0d0
} WMArm7Buf;

// The ARM7 WM library's own work area (wmspW). It is the last block of the
// ARM7's main-memory BSS: it ends where SDK_MAIN_ARENA_LO starts. Fields past
// 0x1000 are reached through a pool word of &wmspW + 0x1000, which is why the
// ROM's literal pools hold 0x023190dc.
typedef struct WMSPWork {
    OSMessageQueue wlRequestQ;      // 0x0000: requests to the WL driver
    u8 unk_0020[8];
    OSMessageQueue wlIndicationQ;   // 0x0028
    u8 unk_0048[0x10];
    OSMessageQueue wlConfirmQ;      // 0x0058: the WL driver's answers
    u8 unk_0078[0x10];
    OSMessageQueue requestQ;        // 0x0088: API requests from the ARM9
    u8 unk_00a8[0x149c];            // threads, stacks, message buffers
    OSArenaId arenaId;              // 0x1544: heap the WL messages come from
    OSHeapHandle heapHandle;        // 0x1548
    WMArm7Buf *wm7buf;              // 0x154c
    WMStatus *status;               // 0x1550: the block shared with the ARM9
    u8 rssiHistory[32];             // 0x1554: last RSSI samples, a ring
    u32 rssiIndex;                  // 0x1574: next ring slot
    // Thread priorities while MP runs and otherwise: [0] the thread at
    // 0x03807134, [1] the WL thread, [2] the thread at 0x03807090.
    u32 mpPriority[3];              // 0x1578
    u32 normalPriority[3];          // 0x1584
} WMSPWork;

void WMSP_CancelVAlarm(void);
void WMSP_CleanSendQueue(u16 aidBitmap);
int WMSP_FlushSendQueue(int timeout, u16 pollBitmap);
int WMSP_PutSendQueue(u32 childBitmap, int priority, u16 port, u32 destBitmap,
                      const u16 *sendData, u16 sendDataSize, WMCallbackFunc callback, void *arg);
void WMSP_IndicateDisconnectionFromMyself(int mode, u16 id, const void *mac);
void WMSP_InitStatus(int flags);
void WMSP_InitVAlarm(void);
void WMSP_SetMPParameter(void *msg);
int WMSP_InitWlDevice(u16 *stage, u16 *status);
void WMSP_PostVAlarmMP(void);
void WMSP_ReplyEndMPError(u16 a, u16 b);
void WMSP_ReplyEndParentError(u16 a, u16 b);
void WMSP_ReplyEndScanError(u16 a, u16 b);
void WMSP_ResumeMaMP(int arg);
u16 WMSP_SetMPParameterCore(const WMMPParam *param, WMMPParam *oldParam);

#ifdef __cplusplus
}
#endif

#endif // NITRO_WM_WM_SP_H
