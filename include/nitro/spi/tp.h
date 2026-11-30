#ifndef NITRO_SPI_TP_H
#define NITRO_SPI_TP_H

// NitroSDK spi/tp: the touch panel, sampled by the ARM7.

#include "include/nds/types.h"
#include "include/tp.h"
#include "include/pxi_fifo.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2);
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw);
void TP_Init(void);
void TP_RequestSamplingAsync(void);
void TP_SetCalibrateParam(const TPCalibrateParam *param);
u32 TP_WaitRawResult(TPData *result);

void TP_WaitBusy(u32 command_flgs);
void TPi_TPCallback(PXIFifoTag tag, u32 data, BOOL err);

#ifdef __cplusplus
}
#endif

#endif // NITRO_SPI_TP_H
