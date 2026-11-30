// flags: -O4,p
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/comm_link.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/comm_scan.h"
#include "include/comm_port.h"
#include "include/comm_send_queue.h"
#include "include/nitro/os/tick.h"
#include "include/wm_work.h"

void Comm_OnInitialized(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        u8 *mac;

        Comm_SetState(1);
        mac = Comm_GetStatusBuffer()->MacAddress;
        *(u16 *)&G_023bd5e0.macAddress[0] = (u16)(mac[0] << 8 | mac[1]);
        *(u16 *)&G_023bd5e0.macAddress[2] = (u16)(mac[2] << 8 | mac[3]);
        *(u16 *)&G_023bd5e0.macAddress[4] = (u16)(mac[4] << 8 | mac[5]);
    } else {
        Comm_SetState(0);
    }
}

// Registers Comm_OnEnded through WM_End, reporting a fault and returning 0
// when the registration does not return 2.

int Comm_EndWM(void)
{
    if (WM_End(Comm_OnEnded) != 2) {
        Comm_SetState(COMM_STATE_FAILED);
        return 0;
    }
    return 1;
}

void Comm_OnEnded(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        if (G_023bd5e0.endMode == 0) {
            Comm_Release();
            Comm_SetState(0);
        } else if (G_023bd5e0.endMode == 11) {
            Comm_SetState(11);
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_ForceState(int unk);

void Comm_BeginRequest(WMCallbackFunc callback, BOOL force)
{
    int result;

    if (G_023bd5e0.busy != 0) {
        return;
    }
    if (force) {
        Comm_ForceState(2);
    } else if (Comm_GetState() >= COMM_STATE_FAILED) {
        return;
    }
    result = WM_Reset(callback);
    G_023bd5e0.busy = 1;
    if (result != 2) {
        Comm_SetState(COMM_STATE_FAILED);
        G_023bd5e0.busy = 0;
    }
}

#define COMM_RETRY_LIMIT 16

void Comm_OnBeginRequest(void *arg)
{
    const WMCallback *cb = arg;

    G_023bd5e0.request = 0;
    Comm_ClearBusy();
    if (cb->errcode == 0) {
        G_023bd5e0.retryCount = 0;
        Comm_SetState(1);
        if (G_023bd5e0.endMode == 0 || G_023bd5e0.endMode == 11) {
            Comm_EndWM();
        }
    } else {
        G_023bd5e0.retryCount++;
        if (G_023bd5e0.retryCount > COMM_RETRY_LIMIT) {
            Comm_SetState(COMM_STATE_ENDED);
        } else {
            Comm_BeginRequest(Comm_OnBeginRequest, TRUE);
        }
    }
}

void Comm_ClearBusy(void)
{
    G_023bd5e0.busy = FALSE;
}

/* A failure state (12 and up) sticks: only 14 may replace it. */
void Comm_SetState(int state)
{
    if (G_023bd5e0.state < COMM_STATE_FAILED || state == COMM_STATE_ENDED) {
        G_023bd5e0.state = state;
    }
}

/* Like Comm_SetState, but replaces any state other than COMM_STATE_ENDED. */
void Comm_ForceState(int state)
{
    if (G_023bd5e0.state != COMM_STATE_ENDED) {
        G_023bd5e0.state = state;
    }
}

BOOL Comm_HasFailed(void)
{
    return G_023bd5e0.state >= COMM_STATE_FAILED;
}

void CommChannels_Init(int count, int capacity)
{
    u8 i;

    G_023bd60c.capacity = capacity;
    G_023bd60c.count = count;
    G_023bd60c.scanChannel = 8;
    G_023bd60c.room = 0;
    if (CommAlloc_023bd5fc == NULL) {
        return;
    }

    G_023bd60c.scanParam = CommAlloc_023bd5fc(0x20, 0x20);
    G_023bd60c.scanBuf = CommAlloc_023bd5fc(sizeof(WMBssDesc), 0x20);
    G_023bd60c.entries = CommAlloc_023bd5fc(G_023bd60c.count * sizeof(CommChannel), 4);
    for (i = 0; i < G_023bd60c.count; i++) {
        CommChannel_Init(&G_023bd60c.entries[i], i, G_023bd60c.capacity);
    }
    OS_CreateAlarm(&G_023bd60c.joinAlarm);
    OS_CreateAlarm(&G_023bd60c.scanAlarm);
}

void CommChannels_Release(void)
{
    u8 i;

    if (CommFree_023bd5ec != NULL) {
        for (i = 0; i < G_023bd60c.count; i++) {
            CommChannel_Release(&G_023bd60c.entries[i]);
        }
        CommFree_023bd5ec(G_023bd60c.entries);
        CommFree_023bd5ec(G_023bd60c.scanParam);
        CommFree_023bd5ec(G_023bd60c.scanBuf);
    }
    G_023bd60c.hostFilter = NULL;
    G_023bd60c.unk_1c = 0;
    G_023bd60c.unk_14 = 0;
    OS_CancelAlarm(&G_023bd60c.joinAlarm);
    G_023bd60c.unk_8 = 0;
    G_023bd60c.scanAlarmPending = 0;
    OS_CancelAlarm(&G_023bd60c.scanAlarm);
}

void CommChannels_SetHostFilter(CommHostFilter filter)
{
    int saved = OS_DisableInterrupts();

    G_023bd60c.hostFilter = filter;
    OS_RestoreInterrupts(saved);
}

/* Only while idle (state 0 or 1). */
void CommChannels_SetScanChannel(u16 channel)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1) {
        G_023bd60c.scanChannel = channel;
    }
}

#define CHANNEL_BITS 16

void Comm_SelectChannel(int room)
{
    u16 mask;
    int bit;
    int channel;

    if (Comm_GetState() != 0 && Comm_GetState() != 1) {
        return;
    }
    mask = WM_GetAllowedChannel();
    if (mask != 0) {
        bit = 0;
        G_023bd60c.room = room;
        if (room >= 3) {
            room++;
        }
        do {
            for (;;) {
                if ((1 << bit) & mask) {
                    channel = bit + 1;
                    break;
                }
                bit = (bit + 1) & (CHANNEL_BITS - 1);
            }
            bit = channel & (CHANNEL_BITS - 1);
        } while (--room >= 0);
        CommChannels_SetScanChannel(channel);
        CommLink_SetChannel(channel);
    } else {
        Comm_SetState(COMM_STATE_ENDED);
    }
}

u8 CommChannels_GetRoom(void)
{
    return G_023bd60c.room;
}

BOOL Comm_OpenRoom(int room, u32 unk_1c, u32 unk_8, u32 unk_2c)
{
    Comm_WaitForReady(0);
    if (Comm_GetState() == 1) {
        Comm_SelectChannel(room);
        Comm_SetState(3);
        if (unk_1c != 0) {
            CommChannel_Clear(&G_023bd60c.entries[G_023bd60c.room]);
        } else {
            CommChannel_ArmHostAlarms(&G_023bd60c.entries[G_023bd60c.room], 500);
            CommChannels_SetHostFilter(NULL);
        }
        G_023bd60c.phase = 0;
        G_023bd60c.unk_1c = unk_1c;
        G_023bd60c.unk_14 = 0;
        OS_CancelAlarm(&G_023bd60c.joinAlarm);
        G_023bd60c.joinWaitEnded = 0;
        G_023bd60c.unk_8 = unk_8;
        G_023bd60c.scanAlarmPending = 1;
        G_023bd60c.scanAlarmMs = unk_2c;
        Comm_StartWMScan();
    }
    return TRUE;
}

void CommChannels_OnScanAlarm(void *arg)
{
    if (G_023bd60c.unk_14 == 0) {
        CommChannels_EndScan();
    }
}

void Comm_EndWMScan(void);

BOOL Comm_RunPhase(void)
{
    if (G_023bd60c.phase == 0) {
        Comm_StartWMScan();
        return TRUE;
    }
    if (G_023bd60c.phase == 1) {
        CommChannel_CancelAlarms(&G_023bd60c.entries[G_023bd60c.room]);
        Comm_EndWMScan();
        return TRUE;
    }
    return FALSE;
}

int CommChannels_EndScan(void) { G_023bd60c.phase = 1; OS_CancelAlarm(&G_023bd60c.scanAlarm); return 1; }

#define SCAN_CHANNEL_TIME 20

void Comm_SetupScanParam(void)
{
    G_023bd60c.scanParam->scanBuf = G_023bd60c.scanBuf;
    G_023bd60c.scanParam->channel = G_023bd60c.scanChannel;
    G_023bd60c.scanParam->maxChannelTime = SCAN_CHANNEL_TIME;
    G_023bd60c.scanParam->bssid[0] = 0xff;
    G_023bd60c.scanParam->bssid[1] = 0xff;
    G_023bd60c.scanParam->bssid[2] = 0xff;
    G_023bd60c.scanParam->bssid[3] = 0xff;
    G_023bd60c.scanParam->bssid[4] = 0xff;
    G_023bd60c.scanParam->bssid[5] = 0xff;
}

#define HOST_LIFETIME 4000
#define JOIN_LATER_DELAY 0x3fec4

BOOL Comm_AcceptHost(const WMStartScanCallback *scan, const CommGameInfo *info);
void FUN_0232b410(CommChannel *channel, int lifetime, const u8 *bssid, u16 tag, u16 linkLevel, void *bss);
/* Thumb veneer at 0x02329f88 that jumps to CommChannels_EndJoinWait. */
void CommChannels_OnJoinAlarm(void *arg);

void Comm_OnScanResult(const WMStartScanCallback *scan)
{
    CommGameInfo buffer;
    CommGameInfo *info = &buffer;

    DC_InvalidateRange(G_023bd60c.scanBuf, sizeof(WMBssDesc));
    if (G_023bd60c.scanBuf->gameInfoLength != 0) {
        MI_CpuCopy8(G_023bd60c.scanBuf->gameInfo.userGameInfo, info, sizeof(buffer));
        DC_StoreRange(info, sizeof(buffer));
        if (Comm_AcceptHost(scan, info)) {
            FUN_0232b410(&G_023bd60c.entries[G_023bd60c.room], HOST_LIFETIME,
                         scan->macAddress, info->tag, scan->linkLevel, G_023bd60c.scanBuf);
            if (G_023bd60c.unk_1c != 0) {
                if (info->tag == COMM_TAG_JOIN_NOW) {
                    CommChannels_EndJoinWait();
                } else if (info->tag == COMM_TAG_JOIN_LATER && G_023bd60c.unk_14 == 0) {
                    OS_CancelAlarm(&G_023bd60c.joinAlarm);
                    OS_SetAlarm(&G_023bd60c.joinAlarm, JOIN_LATER_DELAY, CommChannels_OnJoinAlarm, NULL);
                    G_023bd60c.unk_14 = 1;
                }
            }
        }
    }
    Comm_RunPhase();
}

void CommChannels_OnJoinAlarm(void *arg)
{
    CommChannels_EndJoinWait();
}

// Stops waiting to join a JOIN_LATER host, then ends the scan.

void CommChannels_EndJoinWait(void)
{
    G_023bd60c.joinWaitEnded = 1;
    OS_CancelAlarm(&G_023bd60c.joinAlarm);
    CommChannels_EndScan();
}

#define HOST_ORDER(host) ((u32)(((host)->orderHi << 16) | (host)->orderLo))

BOOL Comm_JoinBestHost(void)
{
    u8 i;
    CommHost *best = NULL;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[G_023bd60c.room], i);
        if (host->length != 0) {
            if (host->tag == COMM_TAG_JOIN_NOW) {
                best = host;
                break;
            } else if (host->tag == COMM_TAG_JOIN_LATER) {
                if (best != NULL) {
                    if (HOST_ORDER(host) > HOST_ORDER(best)) {
                        best = host;
                    }
                } else {
                    best = host;
                }
            }
        }
    }
    if (best != NULL) {
        Comm_JoinHost(best, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL Comm_AcceptHost(const WMStartScanCallback *scan, const CommGameInfo *info)
{
    if (G_023bd60c.scanBuf->gameInfo.ggid == 0 && info->room == CommChannels_GetRoom()
        && info->version == COMM_GAME_INFO_VERSION) {
        if (G_023bd60c.hostFilter != NULL) {
            return G_023bd60c.hostFilter(scan);
        }
        return TRUE;
    }
    return FALSE;
}

CommHost *Comm_FindHost(int channel)
{
    u8 i;
    CommHost *host;

    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[channel], i);
        if (host->length != 0 && host->tag == COMM_TAG_JOIN_NOW) {
            return host;
        }
    }
    for (i = 0; i < COMM_HOSTS_PER_CHANNEL; i++) {
        host = CommChannel_GetHost(&G_023bd60c.entries[channel], i);
        if (host->length != 0) {
            return host;
        }
    }
    return NULL;
}

void Comm_StartWMScan(void)
{
    if (Comm_HasFailed() == 0 && (Comm_SetupScanParam(), WM_StartScan(Comm_OnScanEvent, G_023bd60c.scanParam) != 2))
        Comm_SetState(COMM_STATE_FAILED);
}

#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

void Comm_OnScanEvent(void *arg)
{
    const WMStartScanCallback *cb = arg;

    if (!Comm_HandleRequest()) {
        if (cb->errcode == 0) {
            if (G_023bd60c.scanAlarmPending != 0 && (s32)G_023bd60c.scanAlarmMs > 0) {
                G_023bd60c.scanAlarmPending = 0;
                OS_CancelAlarm(&G_023bd60c.scanAlarm);
                OS_SetAlarm(&G_023bd60c.scanAlarm, OS_MilliSecondsToTicks((s32)G_023bd60c.scanAlarmMs),
                            CommChannels_OnScanAlarm, NULL);
            }
            if (cb->state != COMM_SCAN_STATE_START) {
                if (cb->state == COMM_SCAN_STATE_FOUND) {
                    Comm_OnScanResult(cb);
                }
            } else {
                Comm_RunPhase();
            }
        } else {
            Comm_SetState(COMM_STATE_FAILED);
        }
    }
}

void Comm_EndWMScan(void)
{
    if (Comm_HasFailed() == 0 && WM_EndScan(Comm_OnScanEnd) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}

void Comm_OnScanEnd(void *arg)
{
    const WMCallback *cb = arg;
    BOOL joined;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        joined = FALSE;
        Comm_SetState(1);
        if (G_023bd60c.joinWaitEnded != 0
            && CommChannel_GetHostCount(&G_023bd60c.entries[G_023bd60c.room]) > 0) {
            joined = Comm_JoinBestHost();
        }
        if (G_023bd60c.unk_8 != 0 && !joined) {
            Comm_StartHost(1);
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void CommLink_Reset(void)
{
    CommMacAddr zero;
    CommMacAddr none;
    int i;

    G_023bd698.aid = 0xffff;
    G_023bd698.unk_38 = 0;
    G_023bd698.leaveRequested = 0;
    G_023bd698.leaving = 0;
    G_023bd698.unk_2c = 0;
    G_023bd698.unk_48 = 0;
    G_023bd698.rejoining = 0;
    G_023bd698.unk_1c = 0;
    G_023bd698.keepAliveBusy = 0;
    G_023bd698.peerTableBusy = 0;
    G_023bd698.peerTablePending = 0;
    G_023bd698.channel = 8;
    G_023bd698.tickLo = 0;
    G_023bd698.tickHi = 0;
    G_023bd698.timeoutMs = 0;
    MI_CpuFill8(&zero, 0, sizeof(zero));
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        none = zero;
        G_023bd7b4[i] = none;
        G_023bd754[i] = none;
    }
    CommPort_Reset();
    CommSendQueue_Clear();
}

void CommLink_Init(void)
{
    if (CommAlloc_023bd5fc != NULL) {
        G_023bd698.parentParam = CommAlloc_023bd5fc(0x40, 0x20);
        G_023bd698.gameInfo = CommAlloc_023bd5fc(0x70, 0x20);
        G_023bd698.mpRecvBufSize = 0x1840;
        G_023bd698.mpRecvBuf = CommAlloc_023bd5fc(G_023bd698.mpRecvBufSize, 0x20);
        G_023bd698.mpSendBufSize = 0xe0;
        G_023bd698.mpSendBuf = CommAlloc_023bd5fc(G_023bd698.mpSendBufSize, 0x20);
        G_023bd698.buf_44 = CommAlloc_023bd5fc(0xc0, 0x20);
        G_023bd698.buf_3c = CommAlloc_023bd5fc(0xc0, 0x20);
        CommPort_Init(0x4000);
        CommSendQueue_Init();
    }
    OS_CreateAlarm(&G_023bd728);
    G_023bd698.timerArmed = 0;
    OS_CreateAlarm(&G_023bd6fc);
    G_023bd698.randSeed = OS_GetTick();
    CommLink_Reset();
}

void CommLink_Release(void)
{
    if (CommFree_023bd5ec != NULL) {
        CommSendQueue_Release();
        CommPort_Release();
        CommFree_023bd5ec(G_023bd698.buf_3c);
        CommFree_023bd5ec(G_023bd698.buf_44);
        CommFree_023bd5ec(G_023bd698.mpSendBuf);
        CommFree_023bd5ec(G_023bd698.mpRecvBuf);
        CommFree_023bd5ec(G_023bd698.gameInfo);
        CommFree_023bd5ec(G_023bd698.parentParam);
    }
    WM_SetPortCallback(12, 0, 0);
}

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

BOOL Comm_EnterRoom(int room, CommHost *host)
{
    G_023bd698.rejoining = 0;
    OS_CancelAlarm(&G_023bd728);
    CommChannels_SetHostFilter(NULL);
    G_023bd698.timerArmed = 0;
    OS_CancelAlarm(&G_023bd6fc);
    G_023bd698.leaveRequested = 0;
    G_023bd698.leaving = 0;
    Comm_WaitForReady(0);
    if (Comm_GetState() == 1) {
        G_023bd698.randSeed = OS_GetTick();
        WM_SetPortCallback(12, Comm_OnLinkEvent, 0);
        Comm_SelectChannel(room);
        CommPort_Reset();
        CommSendQueue_Clear();
        G_023bd698.keepAliveBusy = 0;
        G_023bd698.peerTableBusy = 0;
        G_023bd698.peerTablePending = 0;
        CommLink_ClearPeerTable();
        if (host == NULL) {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            return Comm_OpenRoom(room, TRUE, TRUE, 500 + (G_023bd698.randSeed % 200) * 2);
        }
        Comm_JoinHost(host, 0);
        return TRUE;
    }
    return FALSE;
}

void Comm_LeaveRoom(void)
{
    u32 saved = OS_DisableInterrupts();

    G_023bd698.rejoining = 0;
    OS_CancelAlarm(&G_023bd728);
    CommChannels_SetHostFilter(NULL);
    if (Comm_GetState() == 7) {
        G_023bd698.leaveRequested = 1;
        G_023bd698.unk_2c = 0;
    } else if (Comm_GetState() != 0 && Comm_GetState() != 1) {
        Comm_ScheduleReset();
    }
    OS_RestoreInterrupts(saved);
    Comm_WaitForReady(0);
}

void Comm_DropLink(void)
{
    u32 saved;

    if (Comm_GetState() == 7) {
        saved = OS_DisableInterrupts();
        G_023bd698.rejoining = 0;
        OS_CancelAlarm(&G_023bd728);
        CommChannels_SetHostFilter(NULL);
        G_023bd698.leaveRequested = 1;
        G_023bd698.unk_2c = 0;
        OS_RestoreInterrupts(saved);
        G_023bd698.leaving = 1;
        Comm_EndWMMP();
    }
}

u32 CommLink_NextRandom(void)
{
    return G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
}

u16 CommLink_GetAid(void)
{
    return G_023bd698.aid;
}

CommMacAddr *CommLink_GetPeerMacTable(void)
{
    return G_023bd7b4;
}

/* Only while idle (state 0 or 1). */
void CommLink_SetChannel(u16 channel)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1) {
        G_023bd698.channel = channel;
    }
}

#define COMM_TAG_KEEP   0xe34d

void Comm_SetGameInfo(u16 tag, u8 unk_5)
{
    CommGameInfo info;

    if (tag == COMM_TAG_KEEP) {
        MI_CpuCopy8(G_023bd698.gameInfo, &info, sizeof(info));
    } else {
        info.tag = tag;
    }
    G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    info.unk_2 = G_023bd698.randSeed;
    info.room = CommChannels_GetRoom();
    info.unk_5 = unk_5;
    info.version = COMM_GAME_INFO_VERSION;
    MI_CpuCopy8(&info, G_023bd698.gameInfo, sizeof(info));
}

#define COMM_MAX_ENTRY 15
#define COMM_PACKET_SIZE 0xc0

void Comm_SetupParentParam(void)
{
    G_023bd698.memberCount = 1;
    Comm_SetGameInfo(COMM_TAG_JOIN_LATER, G_023bd698.memberCount);
    G_023bd698.gameInfoLength = sizeof(CommGameInfo);
    MIi_CpuClearFast(0, G_023bd698.parentParam, sizeof(WMParentParam));
    G_023bd698.parentParam->ggid = 0;
    G_023bd698.parentParam->entryFlag = 1;
    G_023bd698.parentParam->maxEntry = COMM_MAX_ENTRY;
    G_023bd698.parentParam->beaconPeriod = CommLink_NextRandom() % 10 + 100;
    G_023bd698.parentParam->parentMaxSize = COMM_PACKET_SIZE;
    G_023bd698.parentParam->childMaxSize = COMM_PACKET_SIZE;
    G_023bd698.tgid++;
    G_023bd698.parentParam->tgid = G_023bd698.tgid;
    G_023bd698.parentParam->channel = G_023bd698.channel;
    G_023bd698.parentParam->userGameInfo = G_023bd698.gameInfo;
    G_023bd698.parentParam->userGameInfoLength = G_023bd698.gameInfoLength;
}

void Comm_SetWMParentParam(void);

void Comm_StartHost(u32 unk_2c)
{
    if (Comm_GetState() == 1) {
        CommLink_CancelTimer();
        Comm_SetState(4);
        G_023bd698.unk_2c = unk_2c;
        Comm_SetupParentParam();
        Comm_SetWMParentParam();
    }
}

void Comm_StartWMConnect(const WMBssDesc *bssDesc);

void Comm_JoinHost(CommHost *host, u32 unk_48)
{
    if (Comm_GetState() == 1) {
        Comm_SetState(5);
        G_023bd698.unk_48 = unk_48;
        Comm_StartWMConnect(&host->bssDesc);
    }
}

void CommLink_SendPeerTable(void)
{
    CommPacketHeader header;

    if (G_023bd698.peerTableBusy == 0) {
        G_023bd698.peerTableBusy = 1;
        G_023bd698.peerTablePending = 0;
        header.kind = 4;
        header.size = sizeof(header) + sizeof(G_023bd7b4);
        header.seed = G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
        MI_CpuCopy8(&header, G_023bd698.buf_44, sizeof(header));
        MI_CpuCopy8(G_023bd7b4, (u8 *)G_023bd698.buf_44 + sizeof(header), sizeof(G_023bd7b4));
        CommSendQueue_Add(12, G_023bd698.buf_44, sizeof(header) + sizeof(G_023bd7b4), 0xffff, CommLink_OnPeerTableSent);
    } else {
        G_023bd698.peerTablePending = 1;
    }
}

void CommLink_OnPeerTableSent(void *arg)
{
    G_023bd698.peerTableBusy = 0;
    if (G_023bd698.peerTablePending != 0) {
        CommLink_SendPeerTable();
    }
}

void CommLink_SendKeepAlive(void)
{
    CommPacketHeader header;

    if (G_023bd698.keepAliveBusy != 0) {
        return;
    }
    G_023bd698.keepAliveBusy = 1;
    header.kind = 5;
    header.size = sizeof(header) + sizeof(G_023bd7b4);
    header.seed = G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    MI_CpuCopy8(&header, G_023bd698.buf_3c, sizeof(header));
    MI_CpuCopy8(G_023bd7b4, (u8 *)G_023bd698.buf_3c + sizeof(header), sizeof(G_023bd7b4));
    CommSendQueue_Add(12, G_023bd698.buf_3c, sizeof(header) + sizeof(G_023bd7b4), 0xffff, CommLink_OnKeepAliveSent);
}

void CommLink_OnKeepAliveSent(void *arg)
{
    G_023bd698.keepAliveBusy = 0;
}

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

void CommLink_OnRejoinAlarm(void *arg)
{
    G_023bd698.rejoining = 0;
    CommChannels_SetHostFilter(NULL);
    if (G_023bd698.aid == 0 && Comm_GetState() == 7) {
        MI_CpuCopy8(G_023bd754, G_023bd7b4, sizeof(G_023bd7b4));
        CommLink_SendPeerTable();
        CommLink_DumpPeerTable();
        return;
    }
    if (Comm_GetState() != 6) {
        G_023bd698.aid = 0xffff;
        CommLink_ClearPeerTable();
        FUN_0232a648(0, Comm_GetStatusBuffer()->MacAddress);
    }
}

/* What is left of a debug dump of the peer table: the reads stay because the
   table is read through a volatile pointer, the printing is compiled out. */
u16 CommLink_DumpPeerTable(void)
{
    u16 half;
    int i;
    volatile CommMacAddr *peer = G_023bd7b4;

    for (i = 0; i < COMM_PEER_COUNT; i++) {
        half = peer->half[0];
        peer++;
    }
    return half;
}

void CommLink_ClearPeerTable(void)
{
    if (G_023bd698.rejoining != 0) {
        MIi_CpuClear16(0, G_023bd754, sizeof(G_023bd754));
    } else {
        MIi_CpuClear16(0, G_023bd7b4, sizeof(G_023bd7b4));
    }
}

#define COMM_IND_STATE_PEER_CHANGED 0x15

void Comm_OnHostPacket(const WMPortRecvCallback *cb);
void Comm_OnControlPacket(const WMPortRecvCallback *cb);

void Comm_OnLinkEvent(void *arg)
{
    const WMPortRecvCallback *cb = arg;
    int state;

    if (Comm_HandleRequest() || CommLink_CheckLeaving()) {
        return;
    }
    state = Comm_GetState();
    if (state != 7 && state != 6 && state != 10 && state != 9) {
        return;
    }
    if (cb->state == COMM_IND_STATE_PEER_CHANGED) {
        if (G_023bd698.aid != 0 && G_023bd698.aid < COMM_PEER_COUNT) {
            Comm_OnHostPacket(cb);
        } else {
            Comm_OnControlPacket(cb);
        }
    }
}

void CommLink_OnTimeout(void *arg)
{
    if (G_023bd698.timerArmed != 0 && Comm_GetState() == 4) {
        Comm_SetState(2);
        Comm_BeginRequest(Comm_OnLinkClosed, FALSE);
    }
    CommLink_CancelTimer();
}

void CommLink_CancelTimer(void)
{
    if (G_023bd698.timerArmed != 0) {
        OS_CancelAlarm(&G_023bd6fc);
        G_023bd698.timerArmed = 0;
    }
}

#define LINK_ALARM_TICKS 0x7fd88

void CommLink_ArmTimer(const WMStartParentCallback *cb)
{
    u64 now = OS_GetTick();

    G_023bd698.tickLo = now;
    G_023bd698.tickHi = now >> 32;
    G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    G_023bd698.timeoutMs = 1200 + (G_023bd698.randSeed % 200) * 5;
    G_023bd698.unk_1c = 0;
    if (G_023bd698.timerArmed == 0) {
        G_023bd698.timerArmed = 1;
        OS_SetAlarm(&G_023bd6fc, LINK_ALARM_TICKS, CommLink_OnTimeout, NULL);
    }
}

#define COMM_TAG_LINK_UPDATE 0xe34d
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void Comm_OnBeaconSent(const WMStartParentCallback *arg)
{
    if (G_023bd698.timeoutMs == 0) {      /* set by CommLink_ArmTimer */
        return;
    }
    CommLink_CancelTimer();
    if (Comm_GetState() == 4) {
        u64 elapsedMs = ((OS_GetTick() - *(u64 *)&G_023bd698.tickLo) << 6) / TICKS_PER_64MS;

        if (elapsedMs > (s32)G_023bd698.timeoutMs) {
            Comm_SetState(2);
            Comm_BeginRequest(Comm_OnLinkClosed, FALSE);
        }
    }
    if (G_023bd698.unk_38 != 0) {
        Comm_SetGameInfo(COMM_TAG_LINK_UPDATE, G_023bd698.memberCount);
        Comm_SetWMGameInfo();
        G_023bd698.unk_38 = 0;
    }
}

void Comm_OnChildJoined(const WMStartParentCallback *arg)
{
    G_023bd698.memberCount++;
    G_023bd698.unk_38 = 1;
    if (Comm_GetState() == 4) {
        CommLink_CancelTimer();
        Comm_SetState(8);
        G_023bd698.aid = 0;
        G_023bd698.unk_2c = 0;
        CommSendQueue_Clear();
        CommLink_ClearPeerTable();
        G_023bd698.unk_1c = 1;
        Comm_SetGameInfo(COMM_TAG_JOIN_NOW, G_023bd698.memberCount);
        Comm_SetWMGameInfo();
    }
    FUN_0232a648(arg->aid, arg->macAddress);
}

void Comm_OnChildLeft(const WMStartParentCallback *arg)
{
    FUN_0232a648(arg->aid, NULL);
    CommLink_SendPeerTable();
    G_023bd698.memberCount--;
    G_023bd698.unk_38 = 1;
    if (G_023bd698.memberCount <= 1) {
        Comm_SetState(2);
        if (G_023bd698.leaveRequested == 0) {
            CommPort_Reset();
            Comm_BeginRequest(Comm_ReopenRoom, FALSE);
        }
    }
}

#define COMM_PACKET_PEER_TABLE 6

void Comm_OnPeerTablePacket(const void *data);

void Comm_OnControlPacket(const WMPortRecvCallback *arg)
{
    u16 head[2];

    if (arg->length != 0) {
        MI_CpuCopy8(arg->data, head, sizeof(head));
        switch (head[0]) {
        case 4:
        case 5:
            break;
        case COMM_PACKET_PEER_TABLE:
            Comm_OnPeerTablePacket(arg->data);
            break;
        }
    }
}

void Comm_OnPeerTablePacket(const void *data)
{
    CommPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    CommLink_SendPeerTable();
    if (Comm_GetState() == 10) {
        Comm_SetState(7);
    }
}

// Child-side indication from Comm_OnChildEvent; nothing to do.
void Comm_OnBeaconLost(const WMStartConnectCallback *cb)
{
}

void Comm_OnConnected(const WMStartConnectCallback *arg)
{
    Comm_SetState(8);
    G_023bd698.aid = arg->aid;
    Comm_StartWMMP();
}

// Child-side indication from Comm_OnChildEvent; nothing to do.
void Comm_OnBeaconRecv(const WMStartConnectCallback *cb)
{
}

void Comm_OnDisconnected(const WMStartConnectCallback *cb)
{
    CommPort_Reset();
    FUN_0232a648(0, NULL);
    if (G_023bd698.leaveRequested == 0) {
        if (Comm_GetState() == 6) {
            G_023bd698.rejoining = 1;
        }
        Comm_BeginRequest(Comm_ReopenRoom, FALSE);
    }
}

void Comm_OnHostPacket(const WMPortRecvCallback *arg)
{
    u16 head[2];

    if (arg->length != 0) {
        MI_CpuCopy8(arg->data, head, sizeof(head));
        switch (head[0]) {
        case 4:
            Comm_OnHostPeerTable(arg->data);
            break;
        case 5:
            break;
        case 6:
            break;
        }
    }
}

void Comm_OnHostPeerTable(const u8 *data)
{
    CommPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    MI_CpuCopy8(data + sizeof(header), G_023bd7b4, sizeof(G_023bd7b4));
    CommLink_DumpPeerTable();
    if (Comm_GetState() == 8 || Comm_GetState() == 9) {
        Comm_SetState(6);
    }
}

BOOL CommLink_CheckLeaving(void)
{
    if (G_023bd698.leaving != 0) {
        return TRUE;
    }
    if (G_023bd698.leaveRequested != 0) {
        G_023bd698.leaving = 1;
        Comm_EndWMMP();
        return TRUE;
    }
    return FALSE;
}

void Comm_SetWMParentParam(void)
{
    if (Comm_HasFailed() == 0 && WM_SetParentParameter(Comm_OnParentParamSet, G_023bd698.parentParam) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}

void Comm_StartWMParent(void);

void Comm_OnParentParamSet(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        Comm_StartWMParent();
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_StartWMParent(void)
{
    if (Comm_HasFailed() == 0)
    {
        G_023bd698.timeoutMs = 0;
        if (WM_StartParent(Comm_OnParentEvent) != 2)
            Comm_SetState(COMM_STATE_FAILED);
    }
}

/* Host event codes (WM_STATECODE_*). */
#define COMM_EVENT_PARENT_START 0
#define COMM_EVENT_BEACON_SENT  2
#define COMM_EVENT_CONNECTED    7
#define COMM_EVENT_DISCONNECTED 9

void Comm_OnParentEvent(void *arg)
{
    const WMStartParentCallback *cb = arg;

    if (Comm_HandleRequest()) {
        CommLink_CancelTimer();
        return;
    }
    if (cb->errcode == 0 && cb->state == COMM_EVENT_DISCONNECTED && G_023bd698.leaveRequested != 0) {
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_EVENT_PARENT_START:
            CommLink_ArmTimer(cb);
            break;
        case COMM_EVENT_BEACON_SENT:
            Comm_OnBeaconSent(cb);
            break;
        case COMM_EVENT_CONNECTED:
            Comm_OnChildJoined(cb);
            break;
        case COMM_EVENT_DISCONNECTED:
            Comm_OnChildLeft(cb);
            break;
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_EndWMParent(void)
{
    if (WM_EndParent(Comm_OnLinkClosed) != 2) Comm_SetState(COMM_STATE_FAILED);
}

void Comm_OnLinkClosed(void *arg)
{
    const WMCallback *cb = arg;
    int room;

    if (cb->apiid == WM_APIID_RESET) {
        Comm_ClearBusy();
    }
    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        Comm_SetState(1);
        G_023bd698.aid = 0xffff;
        G_023bd698.leaveRequested = 0;
        G_023bd698.leaving = 0;
        if (G_023bd698.unk_2c != 0) {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            room = CommChannels_GetRoom();
            Comm_OpenRoom(room, TRUE, TRUE, 500 + (G_023bd698.randSeed % 200) * 2);
        } else {
            CommLink_Reset();
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_StartWMConnect(const WMBssDesc *bssDesc)
{
    if (Comm_HasFailed() == 0 && WM_StartConnectEx(Comm_OnChildEvent, bssDesc, NULL, TRUE, 0) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}

/* Child event codes (WM_STATECODE_*). */
#define COMM_EVENT_BEACON_LOST  6
#define COMM_EVENT_BEACON_RECV  8

#define COMM_RESULT_FAILED      1
#define COMM_RESULT_NO_ENTRY    12

void Comm_OnChildEvent(void *arg)
{
    const WMStartConnectCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0 && cb->state == COMM_EVENT_DISCONNECTED && G_023bd698.leaveRequested != 0) {
        Comm_ScheduleReset();
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_EVENT_BEACON_LOST:
            Comm_OnBeaconLost(cb);
            break;
        case COMM_EVENT_CONNECTED:
            Comm_OnConnected(cb);
            break;
        case COMM_EVENT_BEACON_RECV:
            Comm_OnBeaconRecv(cb);
            break;
        case COMM_EVENT_DISCONNECTED:
            Comm_OnDisconnected(cb);
            break;
        default:
            Comm_SetState(COMM_STATE_FAILED);
            break;
        }
    } else if (cb->errcode == COMM_RESULT_FAILED) {
        if (G_023bd698.unk_48 != 0) {
            Comm_BeginRequest(Comm_RetryOpenRoom, FALSE);
        } else {
            Comm_SetState(1);
        }
    } else if (cb->errcode == COMM_RESULT_NO_ENTRY) {
        Comm_SetState(13);
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_WMDisconnect(u16 aid)
{
    if (Comm_HasFailed() == 0 && WM_Disconnect(Comm_OnDisconnectDone, aid) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}

void Comm_OnDisconnectDone(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        Comm_SetState(1);
        G_023bd698.leaveRequested = 0;
        G_023bd698.leaving = 0;
        CommLink_Reset();
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_SetWMGameInfo(void)
{
    if (Comm_HasFailed() == 0 &&
        WM_SetGameInfo(Comm_OnGameInfoSet,
                     G_023bd698.gameInfo,
                     G_023bd698.gameInfoLength,
                     0,
                     G_023bd698.tgid,
                     1) != 2)
    {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_OnGameInfoSet(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        if (G_023bd698.unk_1c != 0) {
            Comm_StartWMMP();
        }
    } else if (G_023bd698.unk_1c != 0) {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_StartWMMP(void)
{
    if (Comm_HasFailed() == 0)
    {
        CommPort_Reset();
        CommSendQueue_Clear();

        G_023bd698.keepAliveBusy = 0;
        G_023bd698.peerTableBusy = 0;
        G_023bd698.peerTablePending = 0;

        if (WM_StartMPEx(Comm_OnDataEvent,
                         G_023bd698.mpRecvBuf,
                         G_023bd698.mpRecvBufSize,
                         G_023bd698.mpSendBuf,
                         G_023bd698.mpSendBufSize,
                         4, 4, 1, 1, 1, 0) != 2)
        {
            Comm_SetState(COMM_STATE_FAILED);
        }
    }
}

/* Data-sharing event codes (WM_STATECODE_*). */
#define COMM_EVENT_MP_START    10
#define COMM_EVENT_MPEND_IND   11
#define COMM_EVENT_MP_IND      12
#define COMM_EVENT_MPACK_IND   13

void FUN_0232a7c4(void);

void Comm_OnDataEvent(void *arg)
{
    const WMStartMPCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_EVENT_MP_START:
            G_023bd698.unk_1c = 0;
            if (G_023bd698.aid == 0) {
                FUN_0232a648(0, Comm_GetStatusBuffer()->MacAddress);
                if (Comm_GetState() == 8) {
                    Comm_SetState(10);
                }
            } else {
                if (Comm_GetState() == 8) {
                    Comm_SetState(9);
                }
                FUN_0232a7c4();
            }
            break;
        case COMM_EVENT_MPEND_IND:
            CommLink_CheckLeaving();
            if (CommSendQueue_IsIdle()) {
                CommLink_SendKeepAlive();
            }
            break;
        case COMM_EVENT_MP_IND:
            CommLink_CheckLeaving();
            break;
        case COMM_EVENT_MPACK_IND:
            break;
        }
    } else if (cb->errcode != 9 && cb->errcode != 13 && cb->errcode != 15) {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_EndWMMP(void)
{
    if (Comm_HasFailed() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(COMM_STATE_FAILED);
}

void Comm_OnDataSharingEnded(void *arg)
{
    const WMCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        if (G_023bd698.leaveRequested != 0) {
            if (G_023bd698.aid == 0) {
                Comm_EndWMParent();
            } else if (G_023bd698.aid != 0) {
                Comm_WMDisconnect(0);
            }
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

#define MAC_ORDER(mac) ((u32)(((mac).half[1] << 16) | (mac).half[2]))

/* 1 + the number of peers whose MAC sorts above ours. */
int CommLink_GetMacRank(void)
{
    /* WM callbacks fill the table in, so it is read through a volatile pointer. */
    volatile CommMacAddr *peers = G_023bd7b4;
    int i;
    u32 mine;
    int rank;

    rank = 1;
    mine = MAC_ORDER(peers[G_023bd698.aid]);
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        if (MAC_ORDER(peers[i]) > mine) {
            rank++;
        }
    }
    return rank;
}

void Comm_ReopenRoom(void *arg)
{
    const WMCallback *cb = arg;

    Comm_ClearBusy();
    if (cb->errcode == 0) {
        Comm_SetState(1);
        if (G_023bd698.rejoining != 0) {
            int rank = CommLink_GetMacRank();

            CommChannels_SetHostFilter(CommLink_IsKnownPeer);
            Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, rank * 800);
            OS_CancelAlarm(&G_023bd728);
            OS_SetAlarm(&G_023bd728, OS_MilliSecondsToTicks(5000), CommLink_OnRejoinAlarm, NULL);
        } else {
            G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
            Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, 500 + (G_023bd698.randSeed % 200) * 2);
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}

void Comm_RetryOpenRoom(void *arg)
{
    const WMCallback *cb = arg;

    Comm_ClearBusy();
    if (cb->errcode == 0) {
        Comm_SetState(1);
        if (G_023bd698.rejoining != 0) {
            OS_CancelAlarm(&G_023bd728);
            OS_SetAlarm(&G_023bd728, OS_MilliSecondsToTicks(5000), CommLink_OnRejoinAlarm, NULL);
        }
        Comm_OpenRoom(CommChannels_GetRoom(), 1, 1, 4000);
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
