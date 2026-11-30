// decomp: module=unk_autoload_0 addr=0x0232b220 name=CommLink_GetMacRank
#include "include/comm_link.h"

#define MAC_ORDER(mac) ((u32)(((mac).half[1] << 16) | (mac).half[2]))

/* 1 + the number of peers whose MAC sorts above ours. */
int CommLink_GetMacRank(void)
{
    /* WM callbacks fill the table in, so it is read through a volatile pointer. */
    volatile CommMacAddr *peers = G_023bd7b4;
    int i;
    u32 mine;
    int rank;

    rank = 1;
    mine = MAC_ORDER(peers[G_023bd698.aid]);
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        if (MAC_ORDER(peers[i]) > mine) {
            rank++;
        }
    }
    return rank;
}
