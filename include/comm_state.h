#ifndef COMM_STATE_H
#define COMM_STATE_H

#include "include/game_common.h"
#include "include/comm_ring.h"
#include "include/os_alarm.h"
#include "include/wm_work.h"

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

struct CommChannel;

#define COMM_HOST_SLOT_USED 1

/* One scanned host, 0xe0 bytes, fetched with CommChannel_GetHost. */
typedef struct CommHost {
    u16 length;         /* 0 = empty slot, COMM_HOST_SLOT_USED */
    u16 unk_2;
    u16 orderHi;
    u16 orderLo;
    volatile u16 tag;   /* COMM_TAG_* */
    u8 unk_a[0xa];
    struct CommChannel *channel;    /* 0x14: owning table, see CommChannel_OnHostExpired */
    u8 unk_18[8];
    WMBssDesc bssDesc;  /* 0x20: handed to WM_StartConnectEx to join */
} CommHost;

/* Alarm tag of a channel's host alarms: id + COMM_ALARM_TAG_BASE. */
#define COMM_ALARM_TAG_BASE 0x80

/* One channel's table of scanned hosts (16 bytes; CommChannels.entries). */
typedef struct CommChannel {
    u8 id;
    u8 hostCount;
    volatile u8 capacity;   /* records in hosts; re-read on every use (CommChannel_Clear reads it twice) */
    u8 pad_3;
    CommHost *hosts;    /* capacity records */
    OSAlarm *alarms;    /* capacity alarms, one per host */
    void (*onHostExpired)(CommHost *host); /* 0x0c: never set (always NULL) */
} CommChannel;

/* Decides whether a scanned host may be joined. */
typedef BOOL (*CommHostFilter)(const WMStartScanCallback *scan);

typedef struct {
    u8 count;
    u8 capacity;        /* hosts per channel table */
    u8 room;            /* chat room index, 0-3 */
    u8 pad_3;
    u16 scanChannel;    /* 0x04: WMScanParam.channel, default 8 */
    u16 pad_6;
    u32 unk_8;
    volatile s32 phase;  /* 0 scanning, 1 connected */
    u32 joinWaitEnded;  /* 0x10: set by CommChannels_EndJoinWait */
    u32 unk_14;
    WMScanParam *scanParam; /* 0x18 */
    u32 unk_1c;
    CommHostFilter hostFilter; /* 0x20, set by CommChannels_SetHostFilter */
    WMBssDesc *scanBuf; /* 0x24: WMScanParam.scanBuf, the last host found */
    u32 scanAlarmPending; /* 0x28: arm scanAlarm on the next scan event */
    u32 scanAlarmMs;    /* 0x2c: how long scanAlarm waits */
    CommChannel *entries; /* 0x30: count tables, one per wireless channel */
    OSAlarm joinAlarm;  /* 0x34 (G_023bd640): delays joining a JOIN_LATER host */
    OSAlarm scanAlarm;  /* 0x60 (G_023bd66c): runs CommChannels_OnScanAlarm */
} CommChannels;

/* Wireless session state at 0x023bd5e0. */
typedef struct {
    u16 dmaNo;          /* 0x00: handed to WM_Initialize */
    u16 pad_2;
    WMArm9Buf *work;    /* 0x04: the WM system buffer handed to WM_Initialize */
    volatile BOOL endMode; /* 0x08: after a reset, 0 ends WM and releases, 11 ends WM and stops, else stays up */
    void (*free)(void *block); /* 0x0c */
    BOOL busy;          /* 0x10: a WM_Reset from Comm_BeginRequest is in flight */
    s32 state;          /* 0x14: see Comm_GetState / Comm_SetState */
    s32 request;        /* 0x18 */
    void *(*alloc)(u32 size, int align); /* 0x1c */
    volatile s32 retryCount;
    u8 macAddress[6];   /* 0x24: this console, see Comm_GetMacAddress */
} CommState;

extern CommState G_023bd5e0;
/* The channel code reaches the allocator hooks through their own symbols. */
extern void (*CommFree_023bd5ec)(void *block);
extern void *(*CommAlloc_023bd5fc)(u32 size, int align);
extern CommChannels G_023bd60c;

BOOL Comm_Init(u16 unk, void *(*alloc)(u32 size, int align), void (*free)(void *block));

#define COMM_PEER_COUNT 16

typedef struct {
    u16 half[3];
} CommMacAddr;

/* Header in front of each control packet a host sends. */
typedef struct {
    u16 kind;
    u16 size;           /* header plus payload */
    u32 seed;           /* fresh CommLink random value */
} CommPacketHeader;

/* Link state block at 0x023bd698. */
typedef struct {
    u16 channel;        /* 0x00: WMParentParam.channel, default 8 */
    u16 mpRecvBufSize;  /* 0x02: bytes in mpRecvBuf */
    u16 gameInfoLength; /* 0x04 */
    u16 memberCount;    /* 0x06: including ourselves */
    u16 tgid;           /* 0x08: bumped each time a room is opened */
    u16 mpSendBufSize;  /* 0x0a: bytes in mpSendBuf */
    volatile u16 aid;   /* 0x0c: 0 when hosting, 0xffff when not linked */
    u8 pad_e[2];
    u32 keepAliveBusy;  /* 0x10: a keep-alive is queued; cleared by CommLink_OnKeepAliveSent */
    u32 rejoining;      /* 0x14: the host dropped us; the room is reopened only to the peers
                           in G_023bd7b4 while the new table collects in G_023bd754 */
    u16 *mpRecvBuf;     /* 0x18: WM_StartMPEx receive buffer */
    u32 unk_1c;
    u32 peerTableBusy;  /* 0x20: a peer table is queued; cleared by CommLink_OnPeerTableSent */
    u32 peerTablePending;   /* 0x24: the table changed while one was queued; send again */
    u16 *mpSendBuf;     /* 0x28: WM_StartMPEx send buffer */
    u32 unk_2c;
    u32 leaveRequested; /* 0x30 */
    u16 *gameInfo;      /* 0x34: the beacon's CommGameInfo (0x70 bytes allocated) */
    u32 unk_38;
    void *buf_3c;       /* 0xc0 bytes */
    u32 leaving;        /* 0x40 */
    void *buf_44;       /* 0xc0 bytes */
    u32 unk_48;
    u32 randSeed;       /* 0x4c */
    WMParentParam *parentParam; /* 0x50 */
    u32 timerArmed;     /* 0x54: G_023bd6fc is set */
    u32 timeoutMs;      /* 0x58: how long a host waits alone before closing the room */
    u32 tickLo;         /* 0x5c: tick when the link timer was last armed */
    u32 tickHi;
} CommLink;

extern CommLink G_023bd698;
extern OSAlarm G_023bd6fc;      /* link timer, runs CommLink_OnTimeout */
extern OSAlarm G_023bd728;      /* rejoin timer, runs CommLink_OnRejoinAlarm */
extern CommMacAddr G_023bd754[COMM_PEER_COUNT];
extern CommMacAddr G_023bd7b4[COMM_PEER_COUNT];

/* Called with each complete message the data port receives. */
typedef void (*CommPortRecvFunc)(u16 sender, const void *data, u32 size);

/* Data port block at 0x023bd814, set up by CommPort_Init. */
typedef struct {
    u16 peer;           /* aid of the transfer partner, 0xffff for none */
    u16 pad_2;
    u32 serial;         /* 0x04: serial of the transfer being announced (CommPort_AnnounceSend) */
    u32 packetSize;     /* 0x08 */
    void *buf_c;        /* 0xc0 bytes */
    void *buf_10;       /* 0xc0 bytes */
    s32 sending;          /* 0x14: 0 idle, 1 sending, 2 acknowledged */
    u32 recvSize;       /* 0x18: size of the message being received, passed to onReceive */
    u32 sentSize;       /* 0x1c: bytes of sendSize already sent */
    s32 lastOffset;     /* 0x20: offset of the last chunk seen, -1 for none */
    u32 relayBusy;      /* 0x24: the host is relaying a chunk from buf_10 */
    volatile u32 sendSize; /* 0x28 */
    u32 controlPending; /* 0x2c: a control message in buf_c is being sent */
    u8 *recvBuf;        /* 0x30: the message being received is assembled here */
    void *buf_34;       /* 0xc0 bytes */
    volatile u32 announceState; /* 0x38: 0 idle, 3 waiting for controlPending to clear */
    CommPortRecvFunc onReceive; /* 0x3c */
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

/* Header in front of every data chunk on port 14. */
typedef struct {
    u32 unk_0;
    u8 sender;          /* 0x04: aid */
    u8 unk_5;
    u8 size;            /* 0x06: payload bytes after the header */
    u8 last;            /* 0x07: 1 on the final chunk */
    u32 offset;         /* 0x08: payload position in the message */
} CommChunkHeader;

extern CommPort G_023bd814;
extern const void *G_02369d04;  /* the message CommPort_Send is sending */
extern CommRing G_023bd854;
extern CommRing G_023bd864;

/* One queued port send (16 bytes), see CommSendQueue_Add. */
typedef struct {
    void *data;
    WMCallbackFunc callback; /* runs when the send completes, see CommSendQueue_OnSent */
    u16 unk_8;
    u16 port;
    u16 size;
    u16 aidMask;
} CommSendItem;

extern BOOL G_023bd874;         /* a send is in flight */
extern CommRing G_023bd878;     /* queue of CommSendItem */

/* Completion and indication handlers the Comm layer hands to the WM library. */
void Comm_OnInitialized(void *arg);
void Comm_OnEnded(void *arg);
void Comm_OnBeginRequest(void *arg);
void Comm_OnScanEvent(void *arg);
void Comm_OnScanEnd(void *arg);
void Comm_OnParentParamSet(void *arg);
void Comm_OnParentEvent(void *arg);
void Comm_OnLinkClosed(void *arg);
void Comm_OnChildEvent(void *arg);
void Comm_OnDisconnectDone(void *arg);
void Comm_OnGameInfoSet(void *arg);
void Comm_OnDataEvent(void *arg);
void Comm_OnDataSharingEnded(void *arg);
void Comm_OnLinkEvent(void *arg);
void Comm_ReopenRoom(void *arg);
void Comm_RetryOpenRoom(void *arg);

/* Resets WM and runs callback when the reset completes. */
void Comm_BeginRequest(WMCallbackFunc callback, BOOL force);

/* Session state (CommState.state). 12 and up are failures, see
   Comm_GetFailureKind; Comm_SetState overwrites a failure only with 14. */
#define COMM_STATE_FAILED   12      /* first failure state: a send or allocation failed */
#define COMM_STATE_ENDED    14      /* ended for good */
int Comm_GetState(void);
void Comm_SetState(int state);
BOOL Comm_HasFailed(void);
BOOL Comm_CanSend(void);
void Comm_ClearBusy(void);
void Comm_ScheduleReset(void);
BOOL Comm_HandleRequest(void);
void Comm_RequestReset(void);
void Comm_RequestEnd(void);
void Comm_RequestStop(void);
void Comm_WaitForReady(BOOL stateZeroEndsWait);
void Comm_Release(void);
const u8 *Comm_GetMacAddress(void);
/* The WM status block, freshly invalidated from the data cache. */
WMStatus *Comm_GetStatusBuffer(void);

BOOL Comm_InitializeWM(void);
void Comm_StartWMScan(void);
void Comm_StartWMMP(void);
void Comm_EndWMMP(void);
void Comm_SetWMGameInfo(void);
void Comm_SetGameInfo(u16 tag, u8 unk_5);

BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c);
void Comm_SelectChannel(int room);
BOOL Comm_RunPhase(void);
void Comm_JoinHost(CommHost *host, u32 unk_48);
void Comm_LeaveRoom(void);
void Comm_DropLink(void);
void Comm_ResetPeers(BOOL leave);

void Comm_StartHost(u32 unk_2c);
void Comm_SendDrawing(const u8 *image, int size);
void FUN_02329524(void);  /* not matched yet; runs after the peer table is wiped */

#ifdef __cplusplus
}
#endif

#endif