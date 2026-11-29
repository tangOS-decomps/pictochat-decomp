#ifndef COMM_STATE_H
#define COMM_STATE_H

#include "include/game_common.h"

/* Tag word in a scanned host's record: JOIN_NOW hosts are taken at once,
   JOIN_LATER hosts only after a short timer (see Comm_OnScanResult). */
#define COMM_TAG_JOIN_NOW   0xbd8a
#define COMM_TAG_JOIN_LATER 0x2348

#define COMM_HOSTS_PER_CHANNEL 8

/* Game info a host advertises in its beacon. */
typedef struct {
    volatile u16 tag;   /* COMM_TAG_* */
    u16 unk_2;
    u8 room;
    u8 unk_5;
    u16 version;
} CommGameInfo;

#define COMM_GAME_INFO_VERSION 4

/* One scanned host, 0xe0 bytes, fetched with FUN_0232b690. */
typedef struct {
    u16 length;         /* 0 = empty slot */
    u16 unk_2;
    u16 orderHi;
    u16 orderLo;
    volatile u16 tag;   /* COMM_TAG_* */
    u8 unk_a[0xd6];
} CommHost;

/* Scan request handed to the wireless driver (laid out like WMScanParam). */
typedef struct {
    void *scanBuf;
    u16 channel;
    u16 maxChannelTime;
    u8 bssid[6];
} CommScanParam;

typedef struct {
    u8 count;
    u8 unk_1;
    u8 room;            /* chat room index, 0-3 */
    u8 pad_3;
    u16 unk_4;
    u16 pad_6;
    u32 unk_8;
    volatile s32 phase;  /* 0 scanning, 1 connected */
    u32 unk_10;
    u32 unk_14;
    CommScanParam *scanParam; /* 0x18 */
    u32 unk_1c;
    BOOL (*hostFilter)(void *bss); /* 0x20, set by FUN_02329d0c */
    void *scanBuf;      /* 0x24: 0xc0 bytes */
    u32 unk_28;
    u32 unk_2c;
    u8 *entries;        /* 0x30: count records of 16 bytes */
    u8 joinAlarm[0x2c]; /* 0x34: OSAlarm, delays joining a JOIN_LATER host */
    u8 alarm_60[0x2c];  /* 0x60: OSAlarm */
} CommChannels;

/* What the wireless driver hands each completion callback. */
typedef struct {
    u16 command;
    u16 result;         /* 0 on success */
} CommCallbackArg;

typedef void (*CommCallback)(const CommCallbackArg *arg);

/* Wireless session state at 0x023bd5e0; FUN_0232996c returns .state. */
typedef struct {
    u16 unk_0;
    u16 pad_2;
    void *unk_4;
    volatile BOOL unk_8;
    void (*free)(void *block); /* 0x0c */
    u32 unk_10;
    s32 state;          /* 0x14 */
    s32 request;        /* 0x18 */
    void *(*alloc)(u32 size, u32 align); /* 0x1c */
    volatile s32 retryCount;
    u8 macAddress[6];   /* 0x24: this console, see FUN_02329994 */
} CommState;

extern CommState G_023bd5e0;
/* The channel code reaches the allocator hooks through their own symbols. */
extern void (*CommFree_023bd5ec)(void *block);
extern void *(*CommAlloc_023bd5fc)(u32 size, u32 align);
extern CommChannels G_023bd60c;

int FUN_0232996c(void);

#endif