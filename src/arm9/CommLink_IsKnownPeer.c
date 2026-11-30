// decomp: module=unk_autoload_0 addr=0x0232a934 name=CommLink_IsKnownPeer
#include "include/comm_scan.h"
#include "include/comm_link.h"

BOOL CommLink_IsKnownPeer(const WMStartScanCallback *scan)
{
    const u8 *src = scan->macAddress;
    volatile CommMacAddr mac;
    int i;
    const CommMacAddr *peer;

    mac.half[0] = (src[0] << 8) | src[1];
    mac.half[1] = (src[2] << 8) | src[3];
    mac.half[2] = (src[4] << 8) | src[5];
    peer = G_023bd7b4;
    for (i = 0; i < COMM_PEER_COUNT; i++, peer++) {
        if (mac.half[0] == peer->half[0] && mac.half[1] == peer->half[1]
            && mac.half[2] == peer->half[2]) {
            return TRUE;
        }
    }
    return FALSE;
}
