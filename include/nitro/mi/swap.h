#ifndef NITRO_MI_SWAP_H
#define NITRO_MI_SWAP_H

// NitroSDK mi_swap: atomic swap of a word or byte in memory.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 MI_SwapWord(u32 setData, vu32 *destp);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_SWAP_H
