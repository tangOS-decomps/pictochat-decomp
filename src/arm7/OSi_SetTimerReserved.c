// decomp: module=arm7 addr=0x022c614c name=OSi_SetTimerReserved
// flags: -noThumb
// size: 0x1c - includes the trailing pool word; Ghidra's cached 0x18 stops at
// `bx lr` (see notes/pictochat-layout.md).
#include "include/nitro/os/tick.h"

// Marks hardware timer `timerNum` as taken by the SDK.

void OSi_SetTimerReserved(int timerNum)
{
    OSi_TimerReserved |= (1 << timerNum);
}
