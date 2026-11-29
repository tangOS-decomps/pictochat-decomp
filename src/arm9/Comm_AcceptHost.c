// decomp: module=unk_autoload_0 addr=0x0232a028 name=Comm_AcceptHost
#include "include/comm_state.h"

#pragma thumb on

u8 CommChannels_GetRoom(void);

BOOL Comm_AcceptHost(const WMStartScanCallback *scan, const CommGameInfo *info)
{
    if (((u32 *)G_023bd60c.scanBuf)[0x44 / 4] == 0 && info->room == CommChannels_GetRoom()
        && info->version == COMM_GAME_INFO_VERSION) {
        if (G_023bd60c.hostFilter != NULL) {
            return G_023bd60c.hostFilter(scan);
        }
        return TRUE;
    }
    return FALSE;
}
