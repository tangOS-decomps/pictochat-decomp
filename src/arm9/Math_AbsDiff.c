#pragma optimize_for_size on
#include "include/game_common.h"

int Math_AbsDiff(int a, int b)
{
    if (a > b) {
        return a - b;
    }
    return b - a;
}
