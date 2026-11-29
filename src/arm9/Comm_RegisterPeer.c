// decomp: module=unk_autoload_0 addr=0x023293fc name=Comm_RegisterPeer
#include "include/comm_queue.h"
#include "include/clock.h"

#pragma thumb on
#pragma optimize_for_size on

#define MESSAGE_KIND_JOIN       0x10
#define MESSAGE_KIND_BIRTHDAY   0x12

typedef struct {
    u16 half[3];
} MacWords;

CommPeer *Comm_FindPeer(const u8 *macAddress);
void *FUN_023260bc(void);
void *Comm_GetMacAddress(void);
void wcsncpy(u16 *dest, const u16 *src, u32 length);
int TextLayout_DrawText(u16 *out, u32 format, const u16 *name);
int TextLayout_SetFont(u16 *out, const u16 *name);
void FUN_02326488(const u16 *text, int kind);
void FUN_023274f8(void);

static inline BOOL IsOwnMac(const u8 *macAddress)
{
    return memcmp(Comm_GetMacAddress(), macAddress, MAC_ADDRESS_LENGTH) == 0 ? TRUE : FALSE;
}

static inline CommPeer *FindFreePeer(void)
{
    int i;

    for (i = 0; i < COMM_PEER_COUNT; i++) {
        if (G_023a0f70[i].active == 0) {
            return &G_023a0f70[i];
        }
    }
    return NULL;
}

void Comm_RegisterPeer(const u8 *macAddress, const CommProfile *profile, BOOL joined)
{
    CommPeer *peer = Comm_FindPeer(macAddress);
    u16 text[0x82];
    u16 name[10];
    ClockDate today;

    if (peer == NULL) {
        wcsncpy(name, profile->name, 10);
        text[0] = 0;
        TextLayout_DrawText(&text[1], *(u32 *)FUN_023260bc(), name);
        if (joined && !IsOwnMac(macAddress)) {
            FUN_02326488(&text[1], MESSAGE_KIND_JOIN);
            Clock_GetDate(&today);
            if (profile->birthMonth == today.month && profile->birthDay == today.day) {
                TextLayout_SetFont(&text[1], name);
                FUN_02326488(&text[1], MESSAGE_KIND_BIRTHDAY);
            }
        }
        peer = FindFreePeer();
    }
    if (peer != NULL) {
        *(MacWords *)peer->macAddress = *(const MacWords *)macAddress;
        peer->profile = *profile;
        peer->active = joined ? COMM_PEER_JOINED : COMM_PEER_KNOWN;
        if (peer->active == COMM_PEER_KNOWN) {
            FUN_023274f8();
        }
    }
}
