// flags: -O4,p
#include "include/tp.h"
#include "include/nitro/os/system.h"
#include "include/nitro/spi/tp.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/os/interrupt.h"
#include "include/cp_div.h"

#pragma push
// PXI receive callback for the touch panel: stores samples the ARM7 sends
// and completes (or fails) the request named in the message.

#pragma thumb on

// Copies the sample the ARM7 left in shared memory into a TPData.
static inline void TPi_CopyTpFromSystemWork(TPData *tp)
{
    TPiData tp_raw;

    tp_raw.halfs[0] = HW_TOUCHPANEL_BUF[0];
    tp_raw.halfs[1] = HW_TOUCHPANEL_BUF[1];
    tp->x = (u16)tp_raw.e.x;
    tp->y = (u16)tp_raw.e.y;
    tp->touch = (u8)tp_raw.e.touch;
    tp->validity = (u8)tp_raw.e.validity;
}

void TPi_TPCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u16 result;
    u16 command;

    result = (u16)(data & SPI_PXI_DATA_MASK);
    command = (u16)((result & 0x7f00) >> 8);

    if (err) {
        G_023c3528.err_flg |= 1 << command;
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }

    if (command == SPI_PXI_COMMAND_TP_AUTO_SAMPLING) {
        G_023c3528.index++;
        if (G_023c3528.index >= G_023c3528.bufSize) {
            G_023c3528.index = 0;
        }
        TPi_CopyTpFromSystemWork(&G_023c3528.samplingBufs[G_023c3528.index]);
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_SUCCESS, (u8)G_023c3528.index);
        }
        return;
    }

    if (!(data & SPI_PXI_END_BIT)) {
        return;
    }

    switch ((u8)result) {
    case SPI_PXI_RESULT_SUCCESS:
        switch (command) {
        case SPI_PXI_COMMAND_TP_SAMPLING:
            TPi_CopyTpFromSystemWork(&G_023c3528.buf);
            G_023c3528.state = TP_STATE_READY;
            break;
        case SPI_PXI_COMMAND_TP_AUTO_ON:
            G_023c3528.state = TP_STATE_AUTO_SAMPLING;
            break;
        case SPI_PXI_COMMAND_TP_AUTO_OFF:
            G_023c3528.state = TP_STATE_READY;
            break;
        }
        G_023c3528.command_flg &= ~(1 << command);
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_SUCCESS, 0);
        }
        return;

    case SPI_PXI_RESULT_EXCLUSIVE:
        result = TP_RESULT_EXCLUSIVE;
        break;
    case SPI_PXI_RESULT_INVALID_PARAMETER:
        result = TP_RESULT_INVALID_PARAMETER;
        break;
    case SPI_PXI_RESULT_ILLEGAL_STATUS:
        result = TP_RESULT_ILLEGAL_STATUS;
        break;

    case SPI_PXI_RESULT_INVALID_COMMAND:
    default:
        goto fatal;
    }

    G_023c3528.err_flg |= 1 << command;
    G_023c3528.command_flg &= ~(1 << command);
    if (G_023c3528.callback != NULL) {
        G_023c3528.callback(command, (u8)result, 0);
    }
    return;

fatal:
    // The ARM7 did not recognise the command: nothing sane to report.
    OSi_TerminateAfterExitHook();
}
#pragma pop

#pragma push
// One-time setup: reset the request state and hook PXI tag 6 once the ARM7
// side is listening.

#pragma thumb on

void TP_Init(void)
{
    if (G_023c3528.initialized) {
        return;
    }
    G_023c3528.initialized = TRUE;

    PXI_Init();

    G_023c3528.index = 0;
    G_023c3528.callback = NULL;
    G_023c3528.samplingBufs = NULL;
    G_023c3528.state = TP_STATE_READY;
    G_023c3528.calibrate_flg = FALSE;
    G_023c3528.command_flg = 0;
    G_023c3528.err_flg = 0;

    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_TOUCHPANEL, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_TOUCHPANEL, TPi_TPCallback);
}
#pragma pop

#pragma push
// Installs a calibration, precomputing 1 << 28 / dotSize with the hardware
// divider so later conversions only multiply. NULL turns calibration off.

#pragma thumb on

void TP_SetCalibrateParam(const TPCalibrateParam *param)
{
    u32 enabled;

    if (param == NULL) {
        G_023c3528.calibrate_flg = FALSE;
        return;
    }

    enabled = OS_DisableInterrupts();

    if (param->xDotSize != 0) {
        CP_SetDiv32_32(0x10000000, (u32)param->xDotSize);
        G_023c3528.calibrate.x0 = param->x0;
        G_023c3528.calibrate.xDotSize = param->xDotSize;
        G_023c3528.calibrate.xDotSizeInv = (s32)CP_GetDivResult32();
    } else {
        G_023c3528.calibrate.x0 = 0;
        G_023c3528.calibrate.xDotSize = 0;
        G_023c3528.calibrate.xDotSizeInv = 0;
    }

    if (param->yDotSize != 0) {
        CP_SetDiv32_32(0x10000000, (u32)param->yDotSize);
        G_023c3528.calibrate.y0 = param->y0;
        G_023c3528.calibrate.yDotSize = param->yDotSize;
        G_023c3528.calibrate.yDotSizeInv = (s32)CP_GetDivResult32();
    } else {
        G_023c3528.calibrate.y0 = 0;
        G_023c3528.calibrate.yDotSize = 0;
        G_023c3528.calibrate.yDotSizeInv = 0;
    }

    OS_RestoreInterrupts(enabled);
    G_023c3528.calibrate_flg = TRUE;
}
#pragma pop

#pragma push
// Asks the ARM7 for one touch sample; the result arrives in TPi_TPCallback.

#pragma thumb on

static inline BOOL TPi_SamplingNow(void)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TOUCHPANEL,
                           SPI_PXI_START_BIT | SPI_PXI_END_BIT | (SPI_PXI_COMMAND_TP_SAMPLING << 8), FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

void TP_RequestSamplingAsync(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (TPi_SamplingNow() == FALSE) {
        OS_RestoreInterrupts(enabled);
        G_023c3528.err_flg |= TP_REQUEST_COMMAND_FLAG_SAMPLING;
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(SPI_PXI_COMMAND_TP_SAMPLING, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }

    G_023c3528.command_flg |= TP_REQUEST_COMMAND_FLAG_SAMPLING;
    G_023c3528.err_flg &= ~TP_REQUEST_COMMAND_FLAG_SAMPLING;
    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Waits for the pending single-sample request, then hands back the raw
// sample. Returns 1 if the request failed.

#pragma thumb on

u32 TP_WaitRawResult(TPData *result)
{
    TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_SAMPLING);

    if (G_023c3528.err_flg & TP_REQUEST_COMMAND_FLAG_SAMPLING) {
        return 1;
    }
    *result = G_023c3528.buf;
    return 0;
}
#pragma pop

#pragma push
// Derives a calibration from two touched reference points: the screen
// distance between them over the raw distance gives the dot size, and the
// midpoint gives the origin. Returns 1 if any input or result is out of range.

#pragma thumb on

#define TP_RAW_MAX    0x1000
#define GX_LCD_SIZE_X 256
#define GX_LCD_SIZE_Y 192

#define IN_S16_RANGE(x) ((x) < 0x8000 && (x) >= -0x8000)

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                 u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)
{
    s32 rx_width;
    s32 dx_width;
    s32 ry_width;
    s32 dy_width;
    s32 tmp32;
    u32 enabled;

    if (raw_x1 >= TP_RAW_MAX || raw_y1 >= TP_RAW_MAX || raw_x2 >= TP_RAW_MAX || raw_y2 >= TP_RAW_MAX) {
        return 1;
    }
    if (dx1 >= GX_LCD_SIZE_X || dx2 >= GX_LCD_SIZE_X || dy1 >= GX_LCD_SIZE_Y || dy2 >= GX_LCD_SIZE_Y) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2) {
        return 1;
    }

    enabled = OS_DisableInterrupts();

    // xDotSize = (raw width << 8) / screen width
    rx_width = raw_x1 - raw_x2;
    dx_width = dx1 - dx2;
    CP_SetDiv32_32((u32)rx_width << 8, (u32)dx_width);

    ry_width = raw_y1 - raw_y2;
    dy_width = dy1 - dy2;
    tmp32 = (s32)CP_GetDivResult32();

    CP_SetDiv32_32((u32)ry_width << 8, (u32)dy_width);

    if (!IN_S16_RANGE(tmp32)) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->xDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_x1 + raw_x2) << 8) - (dx1 + dx2) * calibrate->xDotSize) >> 7);
    if (!IN_S16_RANGE(tmp32)) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->x0 = (s16)tmp32;

    tmp32 = (s32)CP_GetDivResult32();
    OS_RestoreInterrupts(enabled);

    if (!IN_S16_RANGE(tmp32)) {
        return 1;
    }
    calibrate->yDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_y1 + raw_y2) << 8) - (dy1 + dy2) * calibrate->yDotSize) >> 7);
    if (!IN_S16_RANGE(tmp32)) {
        return 1;
    }
    calibrate->y0 = (s16)tmp32;
    return 0;
}
#pragma pop

#pragma push
// Converts a raw touch sample to screen pixels with the installed
// calibration, clamping to the 256x192 screen. Copies as-is when there is none.

#pragma thumb on

void TP_GetCalibratedPoint(TPData *disp, const TPData *raw)
{
    TPiCalibrateParam *cal;

    if (!G_023c3528.calibrate_flg) {
        *disp = *raw;
        return;
    }

    disp->touch = raw->touch;
    disp->validity = raw->validity;

    if (raw->touch == 0) {
        disp->x = 0;
        disp->y = 0;
        return;
    }

    cal = &G_023c3528.calibrate;

    disp->x = (u16)((((s64)(raw->x << 2) - cal->x0) * cal->xDotSizeInv) >> 22);
    if ((s16)disp->x < 0) {
        disp->x = 0;
    } else if ((s16)disp->x > GX_LCD_SIZE_X - 1) {
        disp->x = GX_LCD_SIZE_X - 1;
    }

    disp->y = (u16)((((s64)(raw->y << 2) - cal->y0) * cal->yDotSizeInv) >> 22);
    if ((s16)disp->y < 0) {
        disp->y = 0;
    } else if ((s16)disp->y > GX_LCD_SIZE_Y - 1) {
        disp->y = GX_LCD_SIZE_Y - 1;
    }
}
#pragma pop

#pragma push
// Spins until none of the given requests are still in flight (the ARM7
// clears their bits from TPi_TPCallback).

#pragma thumb on

void TP_WaitBusy(u32 command_flgs)
{
    while (*(volatile u16 *)&G_023c3528.command_flg & command_flgs) {
    }
}
#pragma pop
