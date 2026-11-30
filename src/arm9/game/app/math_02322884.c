// flags: -O4,p
#include "include/game_common.h"
#include "include/screen_transition.h"

#pragma push
#pragma optimize_for_size on

u16 Math_RatioFx4(int numerator, int denominator)
{
    return (u16)((numerator << 4) / denominator);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Math_RemainingRatioFx4(int from, int to)
{
    return (u16)(((to - from) << 4) / to);
}
#pragma pop
