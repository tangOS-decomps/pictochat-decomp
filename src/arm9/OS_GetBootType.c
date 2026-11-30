#include "include/nitro/os/system.h"

#pragma thumb on


// How the program was started (card, download play, ...).
unsigned short OS_GetBootType(void)
{
    return OS_GetBootInfo()->bootType;
}

