// decomp: module=unk_autoload_0 addr=0x0232a57c name=Comm_SetupParentParam
#include "include/comm_state.h"

#pragma thumb on

#define COMM_MAX_ENTRY 15
#define COMM_PACKET_SIZE 0xc0

void Comm_SetGameInfo(u16 tag, u8 unk_5);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
u32 CommLink_NextRandom(void);

void Comm_SetupParentParam(void)
{
    G_023bd698.memberCount = 1;
    Comm_SetGameInfo(COMM_TAG_JOIN_LATER, G_023bd698.memberCount);
    G_023bd698.gameInfoLength = sizeof(CommGameInfo);
    MIi_CpuClearFast(0, G_023bd698.parentParam, sizeof(CommParentParam));
    G_023bd698.parentParam->ggid = 0;
    G_023bd698.parentParam->entryFlag = 1;
    G_023bd698.parentParam->maxEntry = COMM_MAX_ENTRY;
    G_023bd698.parentParam->beaconPeriod = CommLink_NextRandom() % 10 + 100;
    G_023bd698.parentParam->parentMaxSize = COMM_PACKET_SIZE;
    G_023bd698.parentParam->childMaxSize = COMM_PACKET_SIZE;
    G_023bd698.tgid++;
    G_023bd698.parentParam->tgid = G_023bd698.tgid;
    G_023bd698.parentParam->channel = G_023bd698.unk_0;
    G_023bd698.parentParam->gameInfo = G_023bd698.buf_34;
    G_023bd698.parentParam->gameInfoLength = G_023bd698.gameInfoLength;
}
