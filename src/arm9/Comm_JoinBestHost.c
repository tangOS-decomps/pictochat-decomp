// decomp: module=unk_autoload_0 addr=0x02329fac name=Comm_JoinBestHost
#include "include/comm_channel.h"

#define HOST_ORDER(host) ((u32)(((host)->orderHi << 16) | (host)->orderLo))


BOOL Comm_JoinBestHost(void)
{
    u8 i;
    CommHost *best = NULL;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[G_023bd60c.room], i);
        if (host->length != 0) {
            if (host->tag == COMM_TAG_JOIN_NOW) {
                best = host;
                break;
            } else if (host->tag == COMM_TAG_JOIN_LATER) {
                if (best != NULL) {
                    if (HOST_ORDER(host) > HOST_ORDER(best)) {
                        best = host;
                    }
                } else {
                    best = host;
                }
            }
        }
    }
    if (best != NULL) {
        Comm_JoinHost(best, 1);
        return TRUE;
    }
    return FALSE;
}
