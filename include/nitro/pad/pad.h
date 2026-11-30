#ifndef NITRO_PAD_PAD_H
#define NITRO_PAD_PAD_H

// NitroSDK pad (ARM7): the X/Y buttons and the lid switch, which only the ARM7
// can read; it polls them on an alarm and publishes them in shared memory.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL PAD_InitXYButton(void);
void PADi_XYButtonAlarmHandler(void *arg);

#ifdef __cplusplus
}
#endif

#endif // NITRO_PAD_PAD_H
