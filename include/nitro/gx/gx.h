#ifndef NITRO_GX_GX_H
#define NITRO_GX_GX_H

// NitroSDK gx: display control, power and the main/sub engine setup.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void GX_Init(void);
s32 GX_VBlankIntr(BOOL enable);
void GX_DispOff(void);

void GX_InitGXState(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_GX_GX_H
