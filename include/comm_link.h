#ifndef COMM_LINK_H
#define COMM_LINK_H

#include "include/comm_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* CommLink: the link block at 0x023bd698 (CommLink in comm_state.h). Own AID,
   the peer MAC tables, keep-alives, and the timers that close or reopen a room. */

void CommLink_Init(void);
void CommLink_Release(void);
void CommLink_Reset(void);
void CommLink_SetChannel(u16 channel);
u16 CommLink_GetAid(void);
u32 CommLink_NextRandom(void);
BOOL CommLink_CheckLeaving(void);

/* Peer tables (G_023bd7b4 current, G_023bd754 being collected). */
CommMacAddr *CommLink_GetPeerMacTable(void);
void CommLink_ClearPeerTable(void);
u16 CommLink_DumpPeerTable(void);
int CommLink_GetMacRank(void);
BOOL CommLink_IsKnownPeer(const WMStartScanCallback *scan);
void CommLink_SendPeerTable(void);
void CommLink_OnPeerTableSent(void *arg);
void CommLink_SendKeepAlive(void);
void CommLink_OnKeepAliveSent(void *arg);

/* Link timer (G_023bd6fc) and rejoin timer (G_023bd728). */
void CommLink_ArmTimer(const WMStartParentCallback *cb);
void CommLink_CancelTimer(void);
void CommLink_OnTimeout(void *arg);
void CommLink_OnRejoinAlarm(void *arg);

void Comm_OnHostPeerTable(const u8 *data);
void FUN_0232a648(u16 aid, const u8 *macAddress);  /* not matched yet */

#ifdef __cplusplus
}
#endif

#endif
