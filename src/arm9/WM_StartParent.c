#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WM_StartParent(WMCallbackFunc callback)
{
    return WMi_StartParentEx(callback, 1);
}
