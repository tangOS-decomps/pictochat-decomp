#pragma optimize_for_size on
#include "include/game_common.h"

extern u16 G_0236d534[0x300];

u16 *BgScreenBuffer_Get(void)
{
    return G_0236d534;
}
