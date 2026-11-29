// decomp: module=unk_autoload_0 addr=0x023292b8 name=Comm_GetPeerPayload
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

#define MAC_ADDRESS_LENGTH 6

typedef struct {
    u8 macAddress[MAC_ADDRESS_LENGTH];
    u8 data[0x4e];
    s32 kind;               /* 0x54 */
} CommPacket;

const u8 *Comm_GetMacAddress(void);
int memcmp(const void *a, const void *b, u32 size);

static inline BOOL IsSameMac(const u8 *a, const u8 *b)
{
    return memcmp(a, b, MAC_ADDRESS_LENGTH) == 0 ? TRUE : FALSE;
}

/* Returns the payload of a kind-2 packet unless it came from this console. */
u8 *Comm_GetPeerPayload(CommPacket *packet)
{
    if (packet->kind == 2 && !IsSameMac(Comm_GetMacAddress(), packet->macAddress)) {
        return packet->data;
    }
    return NULL;
}
