#ifndef NITRO_SPI_TP_H
#define NITRO_SPI_TP_H

// NitroSDK spi/tp: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/tp.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2);
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw);
void TP_Init(void);
void TP_RequestSamplingAsync(void);
void TP_SetCalibrateParam(const TPCalibrateParam *param);
u32 TP_WaitRawResult(TPData *result);

#ifdef __cplusplus
}
#endif

#endif // NITRO_SPI_TP_H
