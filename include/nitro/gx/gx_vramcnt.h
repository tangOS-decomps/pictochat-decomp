#ifndef NITRO_GX_GX_VRAMCNT_H
#define NITRO_GX_GX_VRAMCNT_H

// NitroSDK gx_vramcnt: handing the VRAM banks to the 2D/3D engines and
// taking them back.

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
