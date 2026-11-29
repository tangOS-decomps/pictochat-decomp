// decomp: module=unk_autoload_0 addr=0x0232b66c name=CommChannel_OnHostExpired
#include "include/comm_state.h"

#pragma thumb on

#define COMM_HOST_SLOT_USED 1

typedef void (*CommHostCallback)(CommHost *host);

/* CommHost seen from its expiry alarm: the owning channel sits at 0x14. */
typedef struct {
    u16 length;
    u8 unk_2[0x12];
    CommChannel *channel;   /* 0x14 */
} CommHostOwner;

void CommChannel_OnHostExpired(CommHost *host)
{
    CommChannel *channel = ((CommHostOwner *)host)->channel;

    if (host->length == COMM_HOST_SLOT_USED) {
        channel->hostCount--;
        host->length = 0;
        if (channel->unk_c != 0) {
            ((CommHostCallback)channel->unk_c)(host);
        }
    }
}
