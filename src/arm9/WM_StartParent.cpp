//cpp
// decomp: module=unk_autoload_0 addr=0x0232cc30 name=WM_StartParent
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_StartParent(WMCallbackFunc callback)
{
    return WMi_StartParentEx(callback, 1);
}
