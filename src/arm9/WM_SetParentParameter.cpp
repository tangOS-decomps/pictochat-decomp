//cpp
// decomp: module=unk_autoload_0 addr=0x0232cb34 name=WM_SetParentParameter
#pragma thumb on
#include "include/wm_work.h"

extern "C" {

int WM_SetParentParameter(WMCallbackFunc callback, const WMParentParam *pparam)
{
    int result;

    result = FUN_0232c520(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (pparam == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (pparam->userGameInfoLength != 0 && pparam->userGameInfo == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (pparam->parentMaxSize + (pparam->KS_Flag ? 42 : 0) > 512 ||
        pparam->childMaxSize + (pparam->KS_Flag ? 6 : 0) > 512)
        return WM_ERRCODE_INVALID_PARAM;

    WmCheckParentParameter(pparam);
    FUN_0232c3bc(WM_APIID_SET_P_PARAM, callback);
    _ZN4CP1514FlushDataCacheEjj((void *)pparam, sizeof(WMParentParam));
    if (pparam->userGameInfoLength != 0)
        _ZN4CP1514FlushDataCacheEjj(pparam->userGameInfo, pparam->userGameInfoLength);
    result = FUN_0232c408(WM_APIID_SET_P_PARAM, 1, pparam);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
}
