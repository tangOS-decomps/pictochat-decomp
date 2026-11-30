// decomp: module=unk_autoload_0 addr=0x0232a9f8 name=CommLink_DumpPeerTable
#include "include/comm_link.h"

/* What is left of a debug dump of the peer table: the reads stay because the
   table is read through a volatile pointer, the printing is compiled out. */
u16 CommLink_DumpPeerTable(void)
{
    u16 half;
    int i;
    volatile CommMacAddr *peer = G_023bd7b4;

    for (i = 0; i < COMM_PEER_COUNT; i++) {
        half = peer->half[0];
        peer++;
    }
    return half;
}
