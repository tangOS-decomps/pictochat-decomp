// decomp: module=unk_autoload_0 addr=0x02329e9c name=Comm_SetupScanParam
#include "include/comm_state.h"

#pragma thumb on

#define SCAN_CHANNEL_TIME 20

void Comm_SetupScanParam(void)
{
    G_023bd60c.scanParam->scanBuf = G_023bd60c.scanBuf;
    G_023bd60c.scanParam->channel = G_023bd60c.unk_4;
    G_023bd60c.scanParam->maxChannelTime = SCAN_CHANNEL_TIME;
    G_023bd60c.scanParam->bssid[0] = 0xff;
    G_023bd60c.scanParam->bssid[1] = 0xff;
    G_023bd60c.scanParam->bssid[2] = 0xff;
    G_023bd60c.scanParam->bssid[3] = 0xff;
    G_023bd60c.scanParam->bssid[4] = 0xff;
    G_023bd60c.scanParam->bssid[5] = 0xff;
}
