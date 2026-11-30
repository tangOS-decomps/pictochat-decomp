// ARM7 wireless driver (WL) work block. The driver keeps a pointer to it at
// 0x0380fff4. Field names are descriptive (the WL library ships without
// symbols); fields no matched code has used yet are left as byte runs.
#ifndef WL_WORK_ARM7_H
#define WL_WORK_ARM7_H

#include "include/nds/types.h"
#include "include/os_alarm.h"
#include "include/os_alloc.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

// A driver buffer. Every block BufList_Alloc hands out starts with this
// header, and the BufList_* functions chain blocks through it.
typedef struct BufNode {
    struct BufNode *prev;       // 0x00: (BufNode *)-1 at the head
    struct BufNode *next;       // 0x04: (BufNode *)-1 at the tail
    u16 owner;                  // 0x08: id of the list holding it
    u16 tag;                    // 0x0a: 0xbf1d while allocated
} BufNode;

typedef struct BufList {
    BufNode *head;              // 0x00
    BufNode *tail;              // 0x04
    u16 count;                  // 0x08
    u16 id;                     // 0x0a: stamped into each node's owner
} BufList;

#define BUFNODE_TAG 0xbf1d

// One entry of the driver's task table (WlTask_Add / WlTask_Pop): tasks of the
// same class are chained by index.
typedef struct WlTask {
    u16 next;                   // 0x00: next task of its class, 0xffff ends
    u16 queued;                 // 0x02
    void *buffer;               // 0x04
} WlTask;

// The TX header the MAC reads in front of each frame in MAC RAM, followed by
// the 802.11 header and the body.
typedef struct WlTxHeader {
    u16 status;                 // 0x00: written back by the MAC
    u16 clientBits;             // 0x02: MP command: the children that have not replied yet
    u16 retryCount;             // 0x04: low byte, written back by the MAC
    u8 unk_06[4];
    u16 bodyLen;                // 0x0a
    u16 frameCtrl;              // 0x0c: 802.11 header from here
    u16 duration;               // 0x0e
    u16 addr1[3];               // 0x10
    u16 addr2[3];               // 0x16
    u16 addr3[3];               // 0x1c
    u16 seqCtrl;                // 0x22
    u16 body[1];                // 0x24: frame body
} WlTxHeader;

// Called when a TX slot's frame is done: (the frame, 1 = WEP failure,
// 2 = sent, 3 = failed).
typedef void (*WlTxDoneFunc)(void *frame, int result);

// One hardware TX slot (the MAC's LOC1..LOC3, command, beacon ... buffers).
typedef struct WlTxSlot {
    u16 active;                 // 0x00: a frame is loaded
    u16 pad_02;
    u16 doneCount;              // 0x04
    u16 pad_06;
    WlTxHeader *macFrame;       // 0x08: where the frame sits in MAC RAM
    struct WlTxFrame *frame;    // 0x0c: the driver frame it was loaded from
    WlTxDoneFunc done;          // 0x10
} WlTxSlot;

#define WL_TX_SLOT_NUM 7
#define WL_TX_SLOT_CMD 3        // MP command (parent) slot
#define WL_TX_SLOT_BEACON 6

// The 0x31c..0x344 part of the work block: settings from WlParam_*.
typedef struct WlMacCfg {
    struct WlStation *stations; // 0x00 (work+0x31c): indexed by AID
    u16 unk_04;
    u16 stationCount;           // 0x06 (work+0x322)
    u8 unk_08[8];
    u16 enableChannel;          // 0x10 (work+0x32c): bitmap of allowed channels
    u16 mode;                   // 0x12 (work+0x32e): requested MAC mode, 0..3
    u8 unk_14[4];
    u16 unk_18;                 // 0x18 (work+0x334): nonzero adds TXREQ bit 14
    u16 wepKeyId;               // 0x1a (work+0x336)
    u8 unk_1c[2];
    // 0x1e (work+0x33a): one bit per WlParam_Set* flag.
    u16 beaconType : 1;         // bit 0
    u16 resBcSsid : 1;          // bit 1
    u16 bit2 : 1;               // bit 2: WlMac_Start sets beacon flag 0x20 from it
    u16 mainAntenna : 1;        // bit 3
    u16 diversity : 1;          // bit 4
    u16 diversityAntenna : 1;   // bit 5
    u16 beaconSendRecvInd : 1;  // bit 6
    u16 bit7 : 1;               // bit 7: AID also goes to W_AID_LOW; skips the TX stop on reset
    u16 flagsRest : 8;
    u16 beaconAdjust;           // 0x20 (work+0x33c): added to W_POST_BEACON
    u16 errorFlags;             // 0x22 (work+0x33e)
    u32 flags;                  // 0x24 (work+0x340)
} WlMacCfg;

// The 0x344..0x42c part: MAC and BSS state.
typedef struct WlMacState {
    u8 unk_00[8];
    u16 state;                  // 0x08 (work+0x34c): 0x40 = associated
    u8 unk_0a[2];
    u16 mode;                   // 0x0c (work+0x350): current MAC mode, 1 = parent, 2 = child
    u16 powerMgtMode;           // 0x0e (work+0x352)
    u16 unk_10;                 // 0x10 (work+0x354)
    u16 unk_12;                 // 0x12 (work+0x356)
    u16 unk_14;                 // 0x14 (work+0x358)
    u8 unk_16[4];
    u16 unk_1a;                 // 0x1a (work+0x35e)
    u8 unk_1c[2];
    u16 ssidLength;             // 0x1e (work+0x362)
    u8 ssid[0x20];              // 0x20 (work+0x364)
    u8 unk_40[0x20];
    u16 basicRates;             // 0x60 (work+0x3a4)
    u16 supportedRates;         // 0x62 (work+0x3a6)
    u16 bssid[3];               // 0x64 (work+0x3a8)
    u16 aid;                    // 0x6a (work+0x3ae)
    u8 unk_6c[2];
    u16 beaconPeriod;           // 0x6e (work+0x3b2): in TU
    u16 dtimPeriod;             // 0x70 (work+0x3b4)
    u16 dtimCount;              // 0x72 (work+0x3b6): counts down to 1, reloads from dtimPeriod
    u16 unk_74;                 // 0x74 (work+0x3b8): reload value of unk_76
    u16 unk_76;                 // 0x76 (work+0x3ba)
    u8 unk_78[2];
    u16 channel;                // 0x7a (work+0x3be)
    u16 beaconFlags;            // 0x7c (work+0x3c0)
    u16 unk_7e;                 // 0x7e (work+0x3c2)
    u16 unk_80;                 // 0x80 (work+0x3c4)
    u8 unk_82[6];
    u16 targetAid;              // 0x88 (work+0x3cc): our parent's AID as a child
    u16 txReqMask;              // 0x8a (work+0x3ce): TXREQ bits this mode uses
    u8 unk_8c[2];
    u16 unk_8e;                 // 0x8e (work+0x3d2)
    u8 unk_90[6];
    u16 beaconTimOffset;        // 0x96 (work+0x3da): TIM element offset in the beacon body
    u8 unk_98[2];
    u16 rxBufLen;               // 0x9a (work+0x3de): bytes of MAC RAM left for the RX ring
    u8 unk_9c[0xa];
    u16 unk_a6;                 // 0xa6 (work+0x3ea): nonzero runs an extra step after an MP command
    u8 unk_a8[0x10];
    u16 reloadCount;            // 0xb8 (work+0x3fc)
    u16 wepErrorCount;          // 0xba (work+0x3fe): WEP sends that failed, or went unanswered too long
    u16 mpEndNoReply;           // 0xbc (work+0x400)
    u16 rxStartHits;            // 0xbe (work+0x402)
    u8 unk_c0[0x28];
} WlMacState;

// The 0x42c..0x4dc part: TX slots and the state around them.
typedef struct WlTxState {
    WlTxSlot slot[WL_TX_SLOT_NUM];  // 0x00 (work+0x42c)
    u32 flags;                  // 0x8c (work+0x4b8)
    struct WlCmdReq *cmdReq;    // 0x90 (work+0x4bc): the MP command being sent
    u8 unk_94[0xc];
    u16 lastCmdSeq;             // 0xa0 (work+0x4cc)
    u16 unk_a2;                 // 0xa2 (work+0x4ce)
    u16 pendingReply;           // 0xa4 (work+0x4d0): MP reply slot, 0xffff when none
    u8 unk_a6[8];
    u16 requeueCount;           // 0xae (work+0x4da): frames put back for another try
} WlTxState;

// The 0x4dc.. part: the RX ring in MAC RAM.
typedef struct WlRxState {
    u16 unk_00;                 // 0x00 (work+0x4dc)
    u16 wepWatchTicks;          // 0x02 (work+0x4de): ticks without a protected frame
    u16 readEnd;                // 0x04 (work+0x4e0): where the ring read stops
    u8 unk_06[0x4a];
} WlRxState;

// AID bitmaps at work+0x52c.
typedef struct WlAidMasks {
    u16 activeCount;            // 0x00 (work+0x52c): live station entries
    u16 activeMask;             // 0x02 (work+0x52e)
    u16 knownMask;              // 0x04 (work+0x530)
    u16 assocMask;              // 0x06 (work+0x532)
    u16 lostMask;               // 0x08 (work+0x534)
    u16 unk_0a;
    u16 unk_0c;                 // 0x0c (work+0x538)
    u16 unk_0e;                 // 0x0e (work+0x53a)
} WlAidMasks;

// RF chip description from the firmware header (bytes 0x40..0x43), kept at
// work+0x5f8.
typedef struct WlFwRfInfo {
    u16 rfType;                 // 0x0: fw 0x40
    u16 rfBits;                 // 0x2: fw 0x41
    u16 rfCount;                // 0x4: fw 0x42
    u16 bbCount;                // 0x6: fw 0x43
    u16 rfExtra;                // 0x8
    u16 pad_a;
    u32 rfSaved;                // 0xc
} WlFwRfInfo;

// Where BufList_Alloc gets its blocks: the OS heap, or a pair of functions
// the driver was given.
typedef union WlBufAllocator {
    OSArenaId arena;
    void *(*func)(u32 size);
} WlBufAllocator;

typedef union WlBufReleaser {
    OSHeapHandle heap;
    void (*func)(void *ptr);
} WlBufReleaser;

// The 0x17c..0x20c part: the block allocator and the lists blocks move
// between.
typedef struct WlBufMan {
    int allocator;              // 0x00 (work+0x17c): 0 = OS heap, 1 = the functions below
    WlBufAllocator alloc;       // 0x04 (work+0x180)
    WlBufReleaser free;         // 0x08 (work+0x184)
    BufList allocList;          // 0x0c (work+0x188): blocks fresh from BufList_Alloc
    BufList txList[3];          // 0x18 (work+0x194): frames waiting for TX slots 0..2
    BufList unk_3c;             // 0x3c (work+0x1b8)
    BufList mgmtList;           // 0x48 (work+0x1c4): received management frames
    BufList unk_54;             // 0x54 (work+0x1d0)
    BufList dataList;           // 0x60 (work+0x1dc): received data frames
    BufList fragList;           // 0x6c (work+0x1e8): received fragments
    BufList taskList;           // 0x78 (work+0x1f4): finished requests going back to the task
    BufList requestList;        // 0x84 (work+0x200)
} WlBufMan;

typedef struct WlWork {
    u16 taskHead[4];            // 0x000: first queued task of each class
    u16 taskTail[4];            // 0x008
    u16 taskLowestClass;        // 0x010
    u16 taskCurClass;           // 0x012
    u8 unk_014[4];
    OSThread thread;            // 0x018: the WL thread
    WlTask task[24];            // 0x0bc
    WlBufMan buf;               // 0x17c
    u8 unk_20c[0x10c];
    struct WlFwConfig *fwConfig;    // 0x318
    WlMacCfg cfg;               // 0x31c
    WlMacState mac;             // 0x344
    WlTxState tx;               // 0x42c
    WlRxState rx;               // 0x4dc
    WlAidMasks masks;           // 0x52c
    u32 txOkCount;              // 0x53c
    u32 txErrorCount;           // 0x540
    u8 unk_544[8];
    u32 txUnicastCount;         // 0x54c
    u32 txMulticastCount;       // 0x550
    u32 txProtectedCount;       // 0x554
    u8 unk_558[0x48];
    u32 cmdRetryTotal;          // 0x5a0
    u8 unk_5a4[8];
    u32 mpCmdCount;             // 0x5ac
    u32 mpReplyCount;           // 0x5b0
    u8 unk_5b4[0x44];
    WlFwRfInfo rf;              // 0x5f8
    // Created together by WlWork_CreateAlarms. alarm[1] is the one
    // WlAlarm_WaitUsec waits on and leaving MAC state 0x40 cancels.
    OSAlarm alarm[3];           // 0x608, 0x634, 0x660
    u8 unk_68c[4];
    u16 features;               // 0x690: debug/feature switches
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

OSThread *WlWork_GetThread(void);
void FUN_022d8bfc(void);            // cancels WL_WORK->alarm[1]
void WlMem_Copy16(void *dst, const void *src, u32 size);

#ifdef __cplusplus
}
#endif

#endif
