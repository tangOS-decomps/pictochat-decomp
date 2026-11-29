// decomp: module=unk_autoload_0 addr=0x02321568 name=BgScreenBuffer_Load
#pragma optimize_for_size on
#include "include/game_common.h"

#define BG_PLANE_0 1
#define BG_PLANE_1 2
#define BG_PLANE_2 4
#define BG_PLANE_3 8

extern u16 G_0236d534[0x300];
extern void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
extern void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
extern void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
extern void GXS_LoadBG3Scr(const void *src, u32 offset, u32 size);

void BgScreenBuffer_Load(int plane)
{
    switch (plane) {
    case BG_PLANE_0:
        GXS_LoadBG0Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_1:
        GXS_LoadBG1Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_2:
        GXS_LoadBG2Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_3:
        GXS_LoadBG3Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    }
}
