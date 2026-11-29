// decomp: module=unk_autoload_0 addr=0x0232d36c name=FUN_0232d36c
#pragma thumb on
#include "include/sys_sync.h"
#include "include/nitro/rtc/rtc.h"

void FUN_0232d36c(void)
{
    RTCRawAdjust param;

    param.adjust = *(u8 *)0x02fffce7;
    RTCi_SetRegAdjust(&param);
}
