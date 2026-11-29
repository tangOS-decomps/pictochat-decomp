#ifndef NITRO_MI_SWAP_H
#define NITRO_MI_SWAP_H

// NitroSDK mi/swap: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 MI_SwapWord(u32 setData, vu32 *destp);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_SWAP_H
