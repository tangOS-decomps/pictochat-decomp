#ifndef PXI_FIFO_H
#define PXI_FIFO_H

// NitroSDK pxi_fifo.c: word messages between the ARM9 and the ARM7 over the
// PXI FIFO, dispatched to one callback per tag.

#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"

#ifdef __cplusplus
extern "C" {
#endif

#define REG_PXI_FIFO_CNT   (*(volatile u16 *)0x04000184)
#define REG_PXI_SUBPINTF   (*(volatile u16 *)0x04000180)
#define REG_PXI_SEND_FIFO  (*(volatile u32 *)0x04000188)
#define REG_PXI_RECV_FIFO  (*(volatile u32 *)0x04100000)

#define PXI_FIFO_CNT_SEND_FULL  0x0002
#define PXI_FIFO_CNT_SEND_CL    0x0008
#define PXI_FIFO_CNT_RECV_EMPTY 0x0100
#define PXI_FIFO_CNT_RECV_RI    0x0400
#define PXI_FIFO_CNT_ERR        0x4000
#define PXI_FIFO_CNT_E          0x8000

// Which subsystem a FIFO word belongs to (its low 5 bits).
enum {
    PXI_FIFO_TAG_EX = 0,
    PXI_FIFO_TAG_USER_0 = 1,
    PXI_FIFO_TAG_USER_1 = 2,
    PXI_FIFO_TAG_SYSTEM = 3,
    PXI_FIFO_TAG_NVRAM = 4,
    PXI_FIFO_TAG_RTC = 5,
    PXI_FIFO_TAG_TOUCHPANEL = 6,
    PXI_FIFO_TAG_SOUND = 7,
    PXI_FIFO_TAG_PM = 8,
    PXI_FIFO_TAG_MIC = 9,
    PXI_FIFO_TAG_WM = 10,
    PXI_FIFO_TAG_FS = 11,
    PXI_FIFO_TAG_OS = 12,
    PXI_FIFO_TAG_CTRDG = 13,
    PXI_FIFO_TAG_CARD = 14,
    PXI_FIFO_TAG_WVR = 15,
    PXI_FIFO_TAG_CTRDG_Ex = 16,
    PXI_FIFO_TAG_CTRDG_PHI = 17,
    PXI_MAX_FIFO_TAG = 32
};

// The SDK types the tag as an enum; this build (-enum int) declares every
// callback with a plain int tag, and mwcc treats an enum parameter as a
// different function type, so the tag type is int here.
typedef int PXIFifoTag;

// Card pull-out reports share the CARD tag.
#define PXI_FIFO_TAG_PULLED_OUT PXI_FIFO_TAG_CARD

#define PXI_PROC_ARM9    0
#define PXI_PROC_ARM7    1

enum {
    PXI_FIFO_SUCCESS = 0,
    PXI_FIFO_FAIL_SEND_ERR = -1,
    PXI_FIFO_FAIL_SEND_FULL = -2,
    PXI_FIFO_FAIL_RECV_ERR = -3,
    PXI_FIFO_FAIL_RECV_EMPTY = -4
};

typedef union PXIFifoMessage {
    u32 raw;
    struct {
        u32 tag : 5;
        u32 err : 1;
        u32 data : 26;
    } e;
} PXIFifoMessage;

typedef void (*PXIFifoCallback)(PXIFifoTag tag, u32 data, BOOL err);

// Each CPU marks the tags it has a callback for in the shared system area.
typedef struct PXISystemWork {
    u8 unk_000[0x388];
    u32 pxiHandleChecker[2];
} PXISystemWork;

#define PXI_SYSTEM_WORK ((PXISystemWork *)0x02FFFC00)

#ifdef SDK_ARM7
extern u16 G_03805258;                                   // FifoCtrlInit
extern PXIFifoCallback G_0380525c[PXI_MAX_FIFO_TAG];     // FifoRecvCallbackTable
#define PXIi_FifoCtrlInit G_03805258
#define PXIi_FifoRecvCallbackTable G_0380525c
#else
extern u16 G_023c34a4;                                   // FifoCtrlInit
extern PXIFifoCallback G_023c34a8[PXI_MAX_FIFO_TAG];     // FifoRecvCallbackTable
#define PXIi_FifoCtrlInit G_023c34a4
#define PXIi_FifoRecvCallbackTable G_023c34a8
#endif

#ifndef SDK_ARM7
// The ARM9 inlines these; the ARM7 has PXIi_SetToFifo out of line (and its
// interrupt helpers are reached through Thumb veneers).
static inline int PXIi_SetToFifo(u32 data)
{
    u32 enabled;

    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_ERR) {
        REG_PXI_FIFO_CNT |= PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;
        return PXI_FIFO_FAIL_SEND_ERR;
    }

    enabled = OS_DisableInterrupts();
    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_SEND_FULL) {
        OS_RestoreInterrupts(enabled);
        return PXI_FIFO_FAIL_SEND_FULL;
    }

    REG_PXI_SEND_FIFO = data;
    OS_RestoreInterrupts(enabled);
    return PXI_FIFO_SUCCESS;
}

static inline int PXIi_GetFromFifo(u32 *data)
{
    u32 enabled;

    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_ERR) {
        REG_PXI_FIFO_CNT |= PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;
        return PXI_FIFO_FAIL_RECV_ERR;
    }

    enabled = OS_DisableInterrupts();
    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_RECV_EMPTY) {
        OS_RestoreInterrupts(enabled);
        return PXI_FIFO_FAIL_RECV_EMPTY;
    }

    *data = REG_PXI_RECV_FIFO;
    OS_RestoreInterrupts(enabled);
    return PXI_FIFO_SUCCESS;
}
#endif // SDK_ARM7

#ifdef __cplusplus
}
#endif

#endif // PXI_FIFO_H
