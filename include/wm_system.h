#ifndef WM_SYSTEM_H
#define WM_SYSTEM_H

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* NitroSDK wm_system.c pieces linked into PictoChat. */

#define WM_ERRCODE_SUCCESS       0
#define WM_ERRCODE_OPERATING     2
#define WM_ERRCODE_ILLEGAL_STATE 3
#define WM_ERRCODE_WM_DISABLE    4
#define WM_ERRCODE_INVALID_PARAM 6
#define WM_ERRCODE_FIFO_ERROR    8

#define WM_STATE_READY 0
#define WM_STATE_STOP  1

#define WM_APIFIFO_BUF_SIZE 0x100
#define PXI_FIFO_TAG_WM     10
#define OS_MESSAGE_NOBLOCK  0
#define OS_MESSAGE_BLOCK    1

typedef struct {
    u16 state;          /* WM_STATE_* */
} WMStatus;

typedef struct {
    u8 *arm7buf;        /* 0x00: the ARM7's half, 0x200 into the system buffer */
    WMStatus *status;   /* 0x04: shared with the ARM7 */
    u32 unk_8;
    u8 *fifo9to7;       /* 0x0c */
    u8 *fifo7to9;       /* 0x10 */
    u16 dmaNo;          /* 0x14 */
    u16 scanOnly;       /* 0x16: cleared on a full init */
    void *callbackTable[45];        /* 0x18: per-API completion callbacks */
    void *portCallbackTable[16];    /* 0xcc */
    void *portCallbackArg[16];      /* 0x10c */
    u32 connectedAidBitmap;         /* 0x14c */
    u16 myAid;                      /* 0x150 */
} WMArm9Buf;

typedef struct {
    u16 initialized;
    u16 pad_2;
    WMArm9Buf *wm9buf;
    void (*unk_8)(void);
    u32 unk_c;
} WMSystemState;

extern WMSystemState G_023bd8a0;
extern u8 G_023bd8b8[];         /* OSMessageQueue of free ARM7 command buffers */

/* mwcc's stdarg for ARM: arguments sit in 4-byte stack slots after the last named one. */
typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)(((u32)&(last) & ~3) + 4))
#define va_arg(ap, type) (*(type *)(((ap) += 4) - 4))
#define va_end(ap) ((void)0)

int WMi_CheckInitialized(void);
u16 *WmGetCommandBuffer4Arm7(void);
int PXI_SendWordByFifo(int tag, u32 data, BOOL err);
BOOL OS_SendMessage(void *queue, void *message, int flags);
void MI_CpuCopy8(const void *src, void *dest, u32 size);

#ifdef __cplusplus
}

namespace CP15 {
void InvalidateDataCache(u32 addr, u32 size);
void FlushDataCache(u32 addr, u32 size);
}
#endif

#endif
