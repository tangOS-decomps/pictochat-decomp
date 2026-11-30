// decomp: module=unk_autoload_0 addr=0x0232b690 name=CommChannel_GetHost
#include "include/comm_channel.h"

/* NULL past the end; note the test lets index == capacity through. */
CommHost *CommChannel_GetHost(CommChannel *channel, u32 index)
{
    if (index > channel->capacity) {
        return NULL;
    }
    return &channel->hosts[index];
}
