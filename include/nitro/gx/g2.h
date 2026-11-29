#ifndef NITRO_GX_G2_H
#define NITRO_GX_G2_H

// NitroSDK gx/g2: 2D background base addresses and window planes for the main
// (G2_) and sub (G2S_) engines.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void * G2S_GetBG0ScrPtr(void);
void * G2S_GetBG1CharPtr(void);
void * G2S_GetBG1ScrPtr(void);
void * G2S_GetBG2CharPtr(void);
void * G2S_GetBG2ScrPtr(void);
void * G2S_GetBG3CharPtr(void);
void * G2S_GetBG3ScrPtr(void);
void G2S_SetWndOBJInsidePlane(int wnd, BOOL effect);
void G2S_SetWndOutsidePlane(int wnd, BOOL effect);
void * G2_GetBG0CharPtr(void);
void * G2_GetBG0ScrPtr(void);
void * G2_GetBG1CharPtr(void);
void * G2_GetBG1ScrPtr(void);
void * G2_GetBG2CharPtr(void);
void * G2_GetBG2ScrPtr(void);
void * G2_GetBG3ScrPtr(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_GX_G2_H
