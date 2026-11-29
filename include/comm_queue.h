#ifndef COMM_QUEUE_H
#define COMM_QUEUE_H

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COMM_SLOT_COUNT 6
#define COMM_SLOT_DATA_SIZE 0x4000
#define COMM_PEER_COUNT 16
#define MAC_ADDRESS_LENGTH 6

/* One received packet buffer. */
typedef struct {
    u8 data[COMM_SLOT_DATA_SIZE];
    u32 length;             /* 0x4000 */
    u8 unk_4004[0x1c];
} CommSlot;

/* Ring of CommSlots: Push hands out the next slot to fill, Pop the oldest filled one. */
typedef struct {
    u8 readIndex;
    u8 writeIndex;
    u8 readable;            /* slots Pop may still hand out */
    u8 written;             /* slots Push has handed out, capped at COMM_SLOT_COUNT */
} CommQueue;

/* A console in the room, found by MAC address. */
typedef struct {
    u16 name[10];
    u16 comment[26];        /* 0x14 */
    u16 unk_48;
    u8 birthMonth;          /* 0x4a */
    u8 birthDay;            /* 0x4b */
} CommProfile;

typedef struct {
    u8 macAddress[MAC_ADDRESS_LENGTH];
    CommProfile profile;    /* 0x06 */
    u16 pad_52;
    BOOL active;            /* 0x54: 0 free, else a COMM_PEER_* value */
} CommPeer;

#define COMM_PEER_JOINED    1
#define COMM_PEER_KNOWN     2

extern CommSlot G_023a5500[COMM_SLOT_COUNT];
extern CommQueue G_023bd5c0;
extern CommPeer G_023a0f70[COMM_PEER_COUNT];

int memcmp(const void *a, const void *b, u32 size);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);

#ifdef __cplusplus
}
#endif

#endif
