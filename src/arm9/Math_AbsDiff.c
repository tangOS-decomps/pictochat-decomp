// decomp: module=unk_autoload_0 addr=0x02321480 name=Math_AbsDiff
#pragma optimize_for_size on
#include "include/game_common.h"

int Math_AbsDiff(int a, int b)
{
    if (a > b) {
        return a - b;
    }
    return b - a;
}
