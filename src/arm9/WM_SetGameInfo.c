// decomp: module=unk_autoload_0 addr=0x0232d098 name=WM_SetGameInfo
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

// Beacon game info is staged here so the ARM7 can read it after the call returns.
extern u16 G_023be360[];
#define wmGameInfoBuf G_023be360

int WM_SetGameInfo(WMCallbackFunc callback, const u16 *userGameInfo, u16 userGameInfoSize,
                            u32 ggid, u16 tgid, u8 attr)
{
    int result;

    result = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_MP_PARENT);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (userGameInfo == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (userGameInfoSize > 0x70)
        return WM_ERRCODE_INVALID_PARAM;

    MIi_CpuCopy16(userGameInfo, wmGameInfoBuf, userGameInfoSize);
    DC_StoreRange(wmGameInfoBuf, userGameInfoSize);
    WMi_SetCallbackTable(WM_APIID_SET_GAMEINFO, callback);
    result = WMi_SendCommand(WM_APIID_SET_GAMEINFO, 5, wmGameInfoBuf, userGameInfoSize, ggid, tgid, attr);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
