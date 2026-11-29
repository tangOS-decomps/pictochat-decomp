// decomp: module=unk_autoload_0 addr=0x02329fac name=Comm_JoinBestHost
#include "include/comm_state.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16
#define HOST_ORDER(host) ((u32)(((host)->orderHi << 16) | (host)->orderLo))

CommHost *CommChannel_GetHost(u8 *entry, u32 index);
void Comm_JoinHost(CommHost *host, int unk);

BOOL Comm_JoinBestHost(void)
{
    u8 i;
    CommHost *best = NULL;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(G_023bd60c.entries + G_023bd60c.room * CHANNEL_ENTRY_SIZE, i);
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
