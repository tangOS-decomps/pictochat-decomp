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
    u8 macAddress[MAC_ADDRESS_LENGTH];
    u8 unk_6[0x4e];
    BOOL active;            /* 0x54 */
} CommPeer;

extern CommSlot G_023a5500[COMM_SLOT_COUNT];
extern CommQueue G_023bd5c0;
extern CommPeer G_023a0f70[COMM_PEER_COUNT];

int memcmp(const void *a, const void *b, u32 size);
void FUN_0233746c(u32 value, void *dest, u32 size);

#ifdef __cplusplus
}
#endif

#endif
