#pragma optimize_for_size on
#include "include/input.h"

int Input_GetHeld(int mask)
{
    return mask & G_0236d50c.held;
}
