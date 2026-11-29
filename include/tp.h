#ifndef TP_H
#define TP_H

// NitroSDK tp.c: the touch panel is sampled by the ARM7; requests and
// results travel over PXI tag 6.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PXI_FIFO_TAG_TOUCHPANEL 6

// Raw sample written by the ARM7 into the shared system area.
#define HW_TOUCHPANEL_BUF ((volatile u16 *)0x02FFFFAA)

#define SPI_PXI_DATA_MASK  0xffff
#define SPI_PXI_END_BIT    0x01000000
#define SPI_PXI_START_BIT  0x02000000

enum {
    SPI_PXI_COMMAND_TP_SAMPLING = 0,
    SPI_PXI_COMMAND_TP_AUTO_ON = 1,
    SPI_PXI_COMMAND_TP_AUTO_OFF = 2,
    SPI_PXI_COMMAND_TP_AUTO_SAMPLING = 0x10
};

enum {
    SPI_PXI_RESULT_SUCCESS = 0,
    SPI_PXI_RESULT_INVALID_COMMAND = 1,
    SPI_PXI_RESULT_INVALID_PARAMETER = 2,
    SPI_PXI_RESULT_ILLEGAL_STATUS = 3,
    SPI_PXI_RESULT_EXCLUSIVE = 4
};

enum {
    TP_RESULT_SUCCESS = 0,
    TP_RESULT_INVALID_PARAMETER = 1,
    TP_RESULT_ILLEGAL_STATUS = 2,
    TP_RESULT_EXCLUSIVE = 3,
    TP_RESULT_PXI_BUSY = 4
};

// Bits in TPWork.command_flg / err_flg, one per request kind.
#define TP_REQUEST_COMMAND_FLAG_SAMPLING  (1 << SPI_PXI_COMMAND_TP_SAMPLING)
#define TP_REQUEST_COMMAND_FLAG_AUTO_ON   (1 << SPI_PXI_COMMAND_TP_AUTO_ON)
#define TP_REQUEST_COMMAND_FLAG_AUTO_OFF  (1 << SPI_PXI_COMMAND_TP_AUTO_OFF)

enum {
    TP_STATE_READY = 0,
    TP_STATE_SAMPLING = 1,
    TP_STATE_AUTO_SAMPLING = 2,
    TP_STATE_AUTO_WAIT_END = 3
};

typedef struct TPData {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;

// Bit layout of one sample as the ARM7 packs it.
typedef union TPiData {
    struct {
        u32 x : 12;
        u32 y : 12;
        u32 touch : 1;
        u32 validity : 2;
        u32 dummy : 5;
    } e;
    u32 raw;
    u16 halfs[2];
} TPiData;

typedef struct TPCalibrateParam {
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
} TPCalibrateParam;

// Calibration with the reciprocal dot sizes precomputed (1 << 28 / dotSize).
typedef struct TPiCalibrateParam {
    s32 x0;
    s32 xDotSize;
    s32 xDotSizeInv;
    s32 y0;
    s32 yDotSize;
    s32 yDotSizeInv;
} TPiCalibrateParam;

typedef void (*TPRecvCallback)(u32 command, u8 result, u8 index);

// tp.c's statics, reached through one base address (0x023c3528).
typedef struct TPWork {
    u16 initialized;
    TPRecvCallback callback;
    TPData buf;
    u16 index;
    u16 frequence;
    TPData *samplingBufs;
    u16 bufSize;
    TPiCalibrateParam calibrate;
    u16 calibrate_flg;
    u16 state;
    u16 err_flg;
    u16 command_flg;
} TPWork;

extern TPWork G_023c3528;

void TP_WaitBusy(u32 command_flgs);
u32 TP_WaitRawResult(TPData *result);

#ifdef __cplusplus
}
#endif

#endif // TP_H
