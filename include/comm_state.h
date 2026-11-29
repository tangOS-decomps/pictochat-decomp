#ifndef COMM_STATE_H
#define COMM_STATE_H

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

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

/* One scanned host, 0xe0 bytes, fetched with CommChannel_GetHost. */
typedef struct {
    u16 length;         /* 0 = empty slot */
    u16 unk_2;
    u16 orderHi;
    u16 orderLo;
    volatile u16 tag;   /* COMM_TAG_* */
    u8 unk_a[0x16];
    u8 bssDesc[0xc0];   /* 0x20 */
} CommHost;

/* One channel's table of scanned hosts (16 bytes; CommChannels.entries). */
typedef struct {
    u8 id;
    u8 hostCount;
    u8 capacity;
    u8 pad_3;
    CommHost *hosts;    /* capacity records */
    u8 *alarms;         /* capacity OSAlarms of 0x2c bytes, one per host */
    u32 unk_c;
} CommChannel;

#define COMM_ALARM_SIZE 0x2c

/* Ring of fixed-size items; count must be a power of two. */
typedef struct {
    u8 *data;
    u32 itemSize;
    u16 head;           /* next item to read */
    u16 tail;           /* next slot to write */
    u16 count;
} CommRing;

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
    BOOL (*hostFilter)(void *bss); /* 0x20, set by CommChannels_SetHostFilter */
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
    u16 state;          /* indications only */
} CommCallbackArg;

typedef void (*CommCallback)(const CommCallbackArg *arg);

/* Host-side events: a child joined or left (laid out like WMStartParentCallback). */
typedef struct {
    u16 command;
    u16 result;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;
    u8 macAddress[6];   /* 0x0a */
    u16 aid;            /* 0x10 */
} CommParentEventArg;

/* Child-side connect result (laid out like WMStartConnectCallback). */
typedef struct {
    u16 command;
    u16 result;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;
    u16 aid;            /* 0x0a: our association id */
} CommConnectArg;

/* Data received on the control port (laid out like WMPortRecvCallback). */
typedef struct {
    u16 command;
    u16 result;
    u16 state;
    u16 port;
    void *recvBuf;
    void *data;         /* 0x0c */
    u16 length;         /* 0x10 */
    u16 aid;            /* 0x12 */
} CommPortRecvArg;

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
    u8 macAddress[6];   /* 0x24: this console, see Comm_GetMacAddress */
} CommState;

extern CommState G_023bd5e0;
/* The channel code reaches the allocator hooks through their own symbols. */
extern void (*CommFree_023bd5ec)(void *block);
extern void *(*CommAlloc_023bd5fc)(u32 size, u32 align);
extern CommChannels G_023bd60c;

int FUN_0232996c(void);

#define COMM_PEER_COUNT 16

typedef struct {
    u16 half[3];
} CommMacAddr;

/* Host-side beacon setup in CommLink.buf_50, laid out like WMParentParam. */
typedef struct {
    void *gameInfo;
    u16 gameInfoLength;
    u16 pad_6;
    u32 ggid;
    u16 tgid;           /* 0x0c */
    u16 entryFlag;      /* 0x0e */
    u16 maxEntry;       /* 0x10 */
    u8 pad_12[6];
    u16 beaconPeriod;   /* 0x18 */
    u8 pad_1a[0x18];
    u16 channel;        /* 0x32 */
    u16 parentMaxSize;  /* 0x34 */
    u16 childMaxSize;   /* 0x36 */
    u8 pad_38[8];
} CommParentParam;

/* Header in front of each control packet a host sends. */
typedef struct {
    u16 kind;
    u16 size;           /* header plus payload */
    u32 seed;           /* fresh CommLink random value */
} CommPacketHeader;

/* Link state block at 0x023bd698. */
typedef struct {
    u16 unk_0;
    u16 bufSize_18;     /* 0x02: size of buf_18 */
    u16 gameInfoLength; /* 0x04 */
    u16 memberCount;    /* 0x06: including ourselves */
    u16 tgid;           /* 0x08: bumped each time a room is opened */
    u16 bufSize_28;     /* 0x0a: size of buf_28 */
    volatile u16 aid;   /* 0x0c: 0 when hosting, 0xffff when not linked */
    u8 pad_e[2];
    u32 unk_10;
    u32 unk_14;
    void *buf_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    void *buf_28;
    u32 unk_2c;
    u32 leaveRequested; /* 0x30 */
    void *buf_34;       /* 0x70 bytes */
    u32 unk_38;
    void *buf_3c;       /* 0xc0 bytes */
    u32 leaving;        /* 0x40 */
    void *buf_44;       /* 0xc0 bytes */
    u32 unk_48;
    u32 randSeed;       /* 0x4c */
    CommParentParam *parentParam; /* 0x50 */
    u32 unk_54;
    u32 unk_58;
    u32 tickLo;         /* 0x5c: tick when the link timer was last armed */
    u32 tickHi;
} CommLink;

extern CommLink G_023bd698;
extern u8 G_023bd6fc[0x2c];     /* OSAlarm */
extern u8 G_023bd728[0x2c];     /* OSAlarm */
extern CommMacAddr G_023bd754[COMM_PEER_COUNT];
extern CommMacAddr G_023bd7b4[COMM_PEER_COUNT];

/* Data port block at 0x023bd814, set up by CommPort_Init. */
typedef struct {
    u16 peer;           /* aid of the transfer partner, 0xffff for none */
    u16 pad_2;
    u32 unk_4;
    u32 packetSize;     /* 0x08 */
    void *buf_c;        /* 0xc0 bytes */
    void *buf_10;       /* 0xc0 bytes */
    s32 sending;          /* 0x14: 0 idle, 1 sending, 2 acknowledged */
    u32 unk_18;
    u32 unk_1c;
    s32 unk_20;
    u32 unk_24;
    u32 sendSize;       /* 0x28 */
    u32 unk_2c;
    void *buf_30;
    void *buf_34;       /* 0xc0 bytes */
    volatile u32 unk_38;
    void (*onReceive)(u16 sender, void *data, u32 size); /* 0x3c */
} CommPort;

#define COMM_PORT_MSG_DATA 0
#define COMM_PORT_MSG_ACK  1
#define COMM_PORT_MSG_DONE 3

/* Control message on the data port (passed to the port 13/14 handlers). */
typedef struct {
    u16 kind;           /* COMM_PORT_MSG_* */
    u16 length;         /* 0x02: sizeof(CommPortMsg) */
    u8 sender;          /* 0x04: aid */
    u8 pad_5;
    u16 target;         /* 0x06: aid, 0xffff for all */
    u32 size;           /* 0x08 */
    u8 unk_c;
    u8 pad_d[3];
    u32 serial;         /* 0x10 */
} CommPortMsg;

extern CommPort G_023bd814;
extern CommRing G_023bd854;
extern CommRing G_023bd864;

/* One queued port send (16 bytes), see CommSendQueue_Add. */
typedef struct {
    void *data;
    void *arg;          /* handed back to the completion callback */
    u16 unk_8;
    u16 port;
    u16 size;
    u16 aidMask;
} CommSendItem;

extern BOOL G_023bd874;         /* a send is in flight */
extern CommRing G_023bd878;     /* queue of CommSendItem */

#ifdef __cplusplus
}
#endif

#endif