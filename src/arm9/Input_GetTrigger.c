// decomp: module=unk_autoload_0 addr=0x023212bc name=Input_GetTrigger
#pragma optimize_for_size on
#include "include/input.h"

int Input_GetTrigger(int mask)
{
    return mask & G_0236d50c.trigger;
}
