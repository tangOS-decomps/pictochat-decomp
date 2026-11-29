//cpp
// decomp: module=unk_autoload_0 addr=0x02321db4 name=BgScreenBuffer_ResetSubBg3
#pragma optimize_for_size on
#include "include/game_common.h"

#define REG_DB_BG3CNT (*(vu16 *)0x0400100E)
#define BG_PLANE_3 8
#define BLANK_TILE_PAIR 0x008E008E

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {
extern u16 *BgScreenBuffer_Get(void);
extern void BgScreenBuffer_Load(int plane);
extern void MIi_CpuClearFast(u32 value, void *dest, u32 size);

void BgScreenBuffer_ResetSubBg3(void)
{
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x810;
    MIi_CpuClearFast(BLANK_TILE_PAIR, BgScreenBuffer_Get(), 0x600);
    CP15::FlushDataCache((u32)BgScreenBuffer_Get(), 0x600);
    BgScreenBuffer_Load(BG_PLANE_3);
}
}
