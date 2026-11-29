#ifndef NITRO_GX_GX_H
#define NITRO_GX_GX_H

// NitroSDK gx/gx: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void GX_Init(void);
s32 GX_VBlankIntr(BOOL enable);

#ifdef __cplusplus
}
#endif

#endif // NITRO_GX_GX_H
