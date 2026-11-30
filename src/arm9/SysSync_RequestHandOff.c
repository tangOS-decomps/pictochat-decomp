#pragma thumb on
#include "include/sys_sync.h"

// Bit 0x80 makes SysSync_Update run the onHandOff callback when it finishes.
void SysSync_RequestHandOff(void)
{
    SysSync_SetFlags(0x80000080);
}
