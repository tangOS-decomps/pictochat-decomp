// decomp: module=unk_autoload_0 addr=0x02321568 name=BgScreenBuffer_Load
#pragma optimize_for_size on
#include "include/game_common.h"

#define BG_PLANE_0 1
#define BG_PLANE_1 2
#define BG_PLANE_2 4
#define BG_PLANE_3 8

extern u16 G_0236d534[0x300];
extern void FUN_023369fc(const void *src, u32 offset, u32 size);
extern void FUN_02336a84(const void *src, u32 offset, u32 size);
extern void FUN_02336b0c(const void *src, u32 offset, u32 size);
extern void FUN_02336b94(const void *src, u32 offset, u32 size);

void BgScreenBuffer_Load(int plane)
{
    switch (plane) {
    case BG_PLANE_0:
        FUN_023369fc(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_1:
        FUN_02336a84(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_2:
        FUN_02336b0c(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_3:
        FUN_02336b94(G_0236d534, 0, sizeof(G_0236d534));
        break;
    }
}
