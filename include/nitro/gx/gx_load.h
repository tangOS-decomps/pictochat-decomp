#ifndef NITRO_GX_GX_LOAD_H
#define NITRO_GX_GX_LOAD_H

// NitroSDK gx/gx_load: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void GXS_LoadBG0Scr(int src, int offset, u32 size);
void GXS_LoadBG1Scr(int src, int offset, u32 size);
void GXS_LoadBG2Char(int src, int offset, u32 size);
void GXS_LoadBG2Scr(int src, int offset, u32 size);
void GXS_LoadBG3Char(int src, int offset, u32 size);
void GXS_LoadBG3Scr(int src, int offset, u32 size);
void GXS_LoadBGPltt(int src, int offset, u32 size);
void GXS_LoadOAM(int src, int offset, u32 size);
void GXS_LoadOBJ(int src, int offset, u32 size);
void GXS_LoadOBJPltt(int src, int offset, u32 size);
void GX_LoadBG1Char(int src, int offset, u32 size);
void GX_LoadBG2Scr(int src, int offset, u32 size);
void GX_LoadOAM(int src, int offset, u32 size);
void GX_LoadOBJ(int src, int offset, u32 size);
void GX_LoadOBJPltt(int src, int offset, u32 size);

#ifdef __cplusplus
}
#endif

#endif // NITRO_GX_GX_LOAD_H
