#ifndef NITRO_GX_GX_VRAMCNT_H
#define NITRO_GX_GX_VRAMCNT_H

// NitroSDK gx/gx_vramcnt: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 GX_DisableBankForLCDC(void);
u32 GX_DisableBankForX_(u16 *banks);
void GX_SetBankForLCDC(int lcdc);
void GX_VRAMCNT_SetLCDC_(int lcdc);

#ifdef __cplusplus
}
#endif

#endif // NITRO_GX_GX_VRAMCNT_H
