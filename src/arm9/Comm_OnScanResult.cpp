//cpp
// decomp: module=unk_autoload_0 addr=0x02329ed0 name=Comm_OnScanResult
#include "include/comm_state.h"

#pragma thumb on

#define CHANNEL_ENTRY_SIZE 16
#define HOST_LIFETIME 4000
#define JOIN_LATER_DELAY 0x3fec4

namespace CP15 {
void InvalidateDataCache(u32 addr, u32 size);
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {

typedef struct {
    u8 unk_0[0xa];
    u8 bssid[6];        /* 0x0a */
    u16 unk_10;
    u16 linkLevel;      /* 0x12 */
} CommScanResult;

void FUN_02337584(const void *src, void *dest, u32 size);
BOOL Comm_AcceptHost(void *bss, const CommGameInfo *info);
void FUN_0232b410(u8 *entry, int lifetime, const u8 *bssid, u16 tag, u16 linkLevel, void *bss);
void CommChannels_EndJoinWait(void);
/* Thumb veneer at 0x02329f88 that jumps to CommChannels_EndJoinWait. */
void CommChannels_OnJoinAlarm(void *arg);
void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);
BOOL Comm_RunPhase(void);

void Comm_OnScanResult(CommScanResult *result)
{
    CommGameInfo buffer;
    CommGameInfo *info = &buffer;

    CP15::InvalidateDataCache((u32)G_023bd60c.scanBuf, 0xc0);
    if (((u16 *)G_023bd60c.scanBuf)[0x3c / 2] != 0) {
        FUN_02337584((u8 *)G_023bd60c.scanBuf + 0x50, info, sizeof(buffer));
        CP15::FlushDataCache((u32)info, sizeof(buffer));
        if (Comm_AcceptHost(result, info)) {
            FUN_0232b410(G_023bd60c.entries + G_023bd60c.room * CHANNEL_ENTRY_SIZE, HOST_LIFETIME,
                         result->bssid, info->tag, result->linkLevel, G_023bd60c.scanBuf);
            if (G_023bd60c.unk_1c != 0) {
                if (info->tag == COMM_TAG_JOIN_NOW) {
                    CommChannels_EndJoinWait();
                } else if (info->tag == COMM_TAG_JOIN_LATER && G_023bd60c.unk_14 == 0) {
                    OS_CancelAlarm(G_023bd60c.joinAlarm);
                    OS_SetAlarm(G_023bd60c.joinAlarm, JOIN_LATER_DELAY, CommChannels_OnJoinAlarm, NULL);
                    G_023bd60c.unk_14 = 1;
                }
            }
        }
    }
    Comm_RunPhase();
}

}
