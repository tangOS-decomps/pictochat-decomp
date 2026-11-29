// decomp: module=unk_autoload_0 addr=0x023212d4 name=Input_GetRelease
#pragma optimize_for_size on
#include "include/input.h"

int Input_GetRelease(int mask)
{
    return mask & G_0236d50c.release;
}
