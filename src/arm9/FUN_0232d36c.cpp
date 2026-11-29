//cpp
// decomp: module=unk_autoload_0 addr=0x0232d36c name=FUN_0232d36c
#pragma thumb on
#include "include/sys_sync.h"

typedef struct UnkParam_02339a24 {
    u32 value : 8;
    u32 unk_8 : 24;
} UnkParam_02339a24;

extern "C" void RTCi_SetRegAdjust(UnkParam_02339a24 *param);

extern "C" void FUN_0232d36c(void)
{
    UnkParam_02339a24 param;

    param.value = *(u8 *)0x02fffce7;
    RTCi_SetRegAdjust(&param);
}
