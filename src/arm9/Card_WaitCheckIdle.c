// decomp: module=unk_autoload_0 addr=0x0232d488 name=Card_WaitCheckIdle
#pragma thumb on
#include "include/sys_sync.h"

void Card_WaitCheckIdle(void)
{
    while (Card_IsCheckBusy())
        Card_PollRemoved();
}
