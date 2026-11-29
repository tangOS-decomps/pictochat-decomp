// decomp: module=unk_autoload_0 addr=0x02321db4 name=BgScreenBuffer_ResetSubBg3
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

#define REG_DB_BG3CNT (*(vu16 *)0x0400100E)
#define BG_PLANE_3 8
#define BLANK_TILE_PAIR 0x008E008E

extern u16 *BgScreenBuffer_Get(void);
extern void BgScreenBuffer_Load(int plane);

void BgScreenBuffer_ResetSubBg3(void)
{
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x810;
    MIi_CpuClearFast(BLANK_TILE_PAIR, BgScreenBuffer_Get(), 0x600);
    DC_StoreRange(BgScreenBuffer_Get(), 0x600);
    BgScreenBuffer_Load(BG_PLANE_3);
}
