// decomp: module=unk_autoload_0 addr=0x0232da88 name=Logo_UnfilterDiff16
#include "include/logo.h"
#pragma thumb on

// BIOS Diff16bitUnFilter.
asm void Logo_UnfilterDiff16(const void *srcp, void *destp)
{
    swi 0x18
    bx lr
}
