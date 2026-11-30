// decomp: module=unk_autoload_0 addr=0x0232a064 name=Comm_FindHost
#include "include/comm_channel.h"


CommHost *Comm_FindHost(int channel)
{
    u8 i;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[channel], i);
        if (host->length != 0 && host->tag == COMM_TAG_JOIN_NOW) {
            return host;
        }
    }
    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[channel], i);
        if (host->length != 0) {
            return host;
        }
    }
    return NULL;
}
