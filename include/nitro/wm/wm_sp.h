#ifndef NITRO_WM_WM_SP_H
#define NITRO_WM_WM_SP_H

// NitroSDK wm/wm_sp: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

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

int WMSP_CancelVAlarm(void);
void WMSP_CleanSendQueue(u16 aidBitmap);
void WMSP_IndicateDisconnectionFromMyself(int mode, u16 id, const void *mac);
void WMSP_InitStatus(int flags);
void WMSP_InitVAlarm(void);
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
