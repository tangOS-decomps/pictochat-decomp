#ifndef COMM_CHANNEL_H
#define COMM_CHANNEL_H

#include "include/comm_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* CommChannels: the scan state at 0x023bd60c (CommChannels in comm_state.h),
   with one CommChannel table of scanned hosts per wireless channel. */

void CommChannel_Init(CommChannel *channel, int id, int capacity);
void CommChannel_Release(CommChannel *channel);
void CommChannel_Clear(CommChannel *channel);
int CommChannel_GetHostCount(CommChannel *channel);
CommHost *CommChannel_GetHost(CommChannel *channel, u32 index);
void CommChannel_ArmHostAlarms(CommChannel *channel, u32 timeoutMs);
void CommChannel_CancelAlarms(CommChannel *channel);
void CommChannel_OnHostExpired(void *arg);

void CommChannels_Init(int count, int capacity);
void CommChannels_Release(void);
u8 CommChannels_GetRoom(void);
void CommChannels_SetScanChannel(u16 channel);
void CommChannels_SetHostFilter(CommHostFilter filter);
void CommChannels_EndJoinWait(void);
BOOL CommChannels_EndScan(void);

#ifdef __cplusplus
}
#endif

#endif
