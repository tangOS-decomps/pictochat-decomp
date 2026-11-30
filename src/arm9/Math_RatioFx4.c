#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/screen_transition.h"

u16 Math_RatioFx4(int numerator, int denominator)
{
    return (u16)((numerator << 4) / denominator);
}
