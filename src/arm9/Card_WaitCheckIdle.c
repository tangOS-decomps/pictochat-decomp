#pragma thumb on
#include "include/sys_sync.h"

void Card_WaitCheckIdle(void)
{
    while (Card_IsCheckBusy())
        Card_PollRemoved();
}
