#ifndef GX_STATE_H
#define GX_STATE_H

// NitroSDK gx.c / gx_state.c / mi_dma.c pieces used by the display setup code.
// gx.c keeps its variables file-static, so the compiler reaches each of them
// through one base address per section; the two structs reproduce that.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define REG_POWCNT       0x04000304
#define REG_DISPCNT      0x04000000
#define REG_DISPSTAT     0x04000004
#define REG_BG0CNT       0x04000008
#define REG_MASTER_BRIGHT 0x0400006C
#define REG_DB_DISPCNT   0x04001000
#define REG_BG2PA        0x04000020
#define REG_DB_BG2PA     0x04001020

#define GX_POWER_ALL      0x020E
#define GX_DMA_NOT_USE    ((u32)-1)
#define DISPCNT_MODE_MASK 0x00030000
#define DISPCNT_MODE_SHIFT 16

// .data of gx.c at 0x0236a178.
typedef struct GXData {
    u16 isDispOn;   // TRUE until GX_DispOff
    u16 unk_02;
    u32 dmaId;      // GXi_DmaId: DMA channel the GX code uses, or GX_DMA_NOT_USE
} GXData;

// .bss of gx.c at 0x023c1910.
typedef struct GXBss {
    u16 dispMode;   // display mode parked while the display is off
    u16 vramLockId; // GXi_VRamLockId
} GXBss;

// gx_state.c: which VRAM banks each user holds (gGXState at 0x023c1914).
typedef struct GXState {
    u16 lcdc;
    u16 bg;
    u16 obj;
    u16 arm7;
    u16 tex;
    u16 texPltt;
    u16 clrImg;
    u16 bgExtPltt;
    u16 objExtPltt;
    u16 subBg;
    u16 subObj;
    u16 subBgExtPltt;
    u16 subObjExtPltt;
} GXState;

#define REG_VRAMCNT      0x04000240

extern GXData G_0236a178;
extern GXBss G_023c1910;
extern GXState G_023c1914;

// GXi_VRamLockId as files outside gx.c see it (the same halfword as
// G_023c1910.vramLockId).
extern u16 G_023c1912;

// GXi_DmaId as files outside gx.c see it (the same word as G_0236a178.dmaId):
// the DMA channel GX_Load* copies with, or GX_DMA_NOT_USE for CPU copies.
extern u32 G_0236a17c;
#define GXi_DmaId G_0236a17c

void GX_InitGXState(void);

#ifdef __cplusplus
}
#endif

#endif // GX_STATE_H
