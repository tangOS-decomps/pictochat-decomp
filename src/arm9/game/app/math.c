// flags: -O4,p
#include "include/game_common.h"

#pragma push
#pragma optimize_for_size on

int Math_AbsDiff(int a, int b)
{
    if (a > b) {
        return a - b;
    }
    return b - a;
}
#pragma pop
