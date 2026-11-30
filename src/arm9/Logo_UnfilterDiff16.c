#include "include/logo.h"
#pragma thumb on

// BIOS Diff16bitUnFilter.
asm void Logo_UnfilterDiff16(const void *srcp, void *destp)
{
    swi 0x18
    bx lr
}
