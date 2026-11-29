// decomp: module=unk_autoload_0 addr=0x0232a064 name=Comm_FindHost
#include "include/comm_state.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16

CommHost *CommChannel_GetHost(u8 *entry, u32 index);

CommHost *Comm_FindHost(int channel)
{
    u8 i;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(G_023bd60c.entries + channel * CHANNEL_ENTRY_SIZE, i);
        if (host->length != 0 && host->tag == COMM_TAG_JOIN_NOW) {
            return host;
        }
    }
    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(G_023bd60c.entries + channel * CHANNEL_ENTRY_SIZE, i);
        if (host->length != 0) {
            return host;
        }
    }
    return NULL;
}
