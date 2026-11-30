// decomp: module=unk_autoload_0 addr=0x02322894 name=Math_RemainingRatioFx4
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/screen_transition.h"

u16 Math_RemainingRatioFx4(int from, int to)
{
    return (u16)(((to - from) << 4) / to);
}
