#include "include/comm_channel.h"

/* A host alarm ran out: the host stopped beaconing, so free its slot. */
void CommChannel_OnHostExpired(void *arg)
{
    CommHost *host = arg;
    CommChannel *channel = host->channel;

    if (host->length == COMM_HOST_SLOT_USED) {
        channel->hostCount--;
        host->length = 0;
        if (channel->onHostExpired != NULL) {
            channel->onHostExpired(host);
        }
    }
}
