#ifndef NITRO_MI_WRAM_H
#define NITRO_MI_WRAM_H

// NitroSDK mi_wram: which CPU owns the shared work RAM banks.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_SetWramBank(u8 mode);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_WRAM_H
