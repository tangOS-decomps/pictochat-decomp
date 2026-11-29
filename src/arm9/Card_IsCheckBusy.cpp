//cpp
// decomp: module=unk_autoload_0 addr=0x0232d4a0 name=Card_IsCheckBusy
#pragma thumb on
#include "include/sys_sync.h"

extern "C" int Card_IsCheckBusy(void)
{
    return cardCheck.state == 1;
}
