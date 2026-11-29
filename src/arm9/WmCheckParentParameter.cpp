//cpp
// decomp: module=unk_autoload_0 addr=0x0232cbc4 name=WmCheckParentParameter
#pragma thumb on
#include "include/wm_work.h"

// Range check of a parent parameter block. WM_SetParentParameter calls it but
// does not act on the result (it only warned in debug builds).
extern "C" int WmCheckParentParameter(const WMParentParam *param)
{
    if (param->userGameInfoLength > 0x70)
        return 0;
    if (param->beaconPeriod < 10 || param->beaconPeriod > 1000)
        return 0;
    if (param->channel < 1 || param->channel > 14)
        return 0;
    return 1;
}
