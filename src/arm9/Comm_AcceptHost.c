// decomp: module=unk_autoload_0 addr=0x0232a028 name=Comm_AcceptHost
#include "include/comm_channel.h"

BOOL Comm_AcceptHost(const WMStartScanCallback *scan, const CommGameInfo *info)
{
    if (G_023bd60c.scanBuf->gameInfo.ggid == 0 && info->room == CommChannels_GetRoom()
        && info->version == COMM_GAME_INFO_VERSION) {
        if (G_023bd60c.hostFilter != NULL) {
            return G_023bd60c.hostFilter(scan);
        }
        return TRUE;
    }
    return FALSE;
}
