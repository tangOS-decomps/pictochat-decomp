// decomp: module=unk_autoload_0 addr=0x0232b220 name=CommLink_GetMacRank
#include "include/game_common.h"

#pragma thumb on

#define COMM_PEER_COUNT 16
#define MAC_ORDER(mac) ((u32)(((mac).half[1] << 16) | (mac).half[2]))

/* The header type moves a load; comm_state.h cannot be volatile without
   breaking CommLink_Reset, so this file reads the table through its own type. */
typedef struct {
    u16 half[3];
} CommMacAddr; /* check_decls: allow - read as volatile */

/* Only the part of CommLink this needs; the peer table is filled in from WM
   callbacks and is read as volatile here. */
typedef struct {
    u8 unk_0[0xc];
    volatile u16 aid;
} CommLinkAid;

extern CommLinkAid G_023bd698;
extern volatile CommMacAddr G_023bd7b4[COMM_PEER_COUNT];

int CommLink_GetMacRank(void)
{
    int i;
    u32 mine;
    int rank;

    rank = 1;
    mine = MAC_ORDER(G_023bd7b4[G_023bd698.aid]);
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        if (MAC_ORDER(G_023bd7b4[i]) > mine) {
            rank++;
        }
    }
    return rank;
}
