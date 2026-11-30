#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/screen_transition.h"

u16 Math_RemainingRatioFx4(int from, int to)
{
    return (u16)(((to - from) << 4) / to);
}
