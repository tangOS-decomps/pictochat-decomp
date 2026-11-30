// decomp: module=unk_autoload_0 addr=0x023294e4 name=Comm_FindPeer
#include "include/comm_queue.h"
#include "include/msl_string.h"

#pragma optimize_for_size on

static inline BOOL IsSameMac(const u8 *a, const u8 *b)
{
    return memcmp(a, b, MAC_ADDRESS_LENGTH) == 0 ? TRUE : FALSE;
}

CommPeer *Comm_FindPeer(const u8 *macAddress)
{
    int i;
    CommPeer *peer;

    for (i = 0; i < COMM_PEER_COUNT; i++) {
        peer = &G_023a0f70[i];
        if (peer->active && IsSameMac(macAddress, peer->macAddress)) {
            return peer;
        }
    }
    return NULL;
}
