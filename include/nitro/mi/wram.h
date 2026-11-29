#ifndef NITRO_MI_WRAM_H
#define NITRO_MI_WRAM_H

// NitroSDK mi/wram: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_SetWramBank(u8 mode);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_WRAM_H
