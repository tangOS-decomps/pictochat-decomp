#pragma thumb on
#include "include/sys_sync.h"

int Card_IsCheckBusy(void)
{
    return cardCheck.state == 1;
}
