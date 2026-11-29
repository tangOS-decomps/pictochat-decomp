#ifndef NITRO_WM_WM_SP_H
#define NITRO_WM_WM_SP_H

// NitroSDK wm_sp: the ARM7 half of the wireless manager. It takes the API
// requests the ARM9 WM library posts over the PXI FIFO, drives the WL driver
// for them and keeps the status block (WMStatus) both CPUs read.

#include "include/nds/types.h"
#include "include/wm_work.h"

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

// The ARM7 WM library's own work area. Only the parts the matched code
// reaches are modelled.
typedef struct WMSPWork {
    u8 unk_000[0x550];
    WMStatus *status;               /* 0x550: the block shared with the ARM9 */
} WMSPWork;

int WMSP_CancelVAlarm(void);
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
