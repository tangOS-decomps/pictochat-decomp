#ifndef COMM_PORT_H
#define COMM_PORT_H

#include "include/comm_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* CommPort: the data port block at 0x023bd814 (CommPort in comm_state.h).
   Port 13 carries CommPortMsg control messages, port 14 the data chunks;
   the host relays both to every child. */

#define COMM_PORT_CONTROL   13      /* CommPortMsg control messages */
#define COMM_PORT_DATA      14      /* CommChunkHeader + payload */
#define COMM_AID_ALL        0xffff  /* every console in the room */
#define COMM_PEER_NONE      0xffff  /* CommPort.peer when no transfer is running */

void CommPort_Init(u32 size);
void CommPort_Release(void);
void CommPort_Reset(void);
void CommPort_SetReceiveCallback(CommPortRecvFunc callback);

BOOL CommPort_CanSend(void);
BOOL CommPort_Send(const void *data, u32 size);
void CommPort_AnnounceSend(void);
void CommPort_HostNextAnnounce(void);
void CommPort_SendDone(u8 status);
void FUN_0232becc(void);           /* sends the next data chunk */

/* WM port callbacks (port 13 control, port 14 data) and their helpers. */
void CommPort_OnControlRecv(void *arg);
void CommPort_OnDataRecv(void *arg);
void CommPort_OnHostData(const WMPortRecvCallback *arg, const CommPortMsg *msg);
void CommPort_OnChunkRecv(const WMPortRecvCallback *arg);
void CommPort_OnPeerLeft(const WMPortRecvCallback *arg);
void CommPort_OnTransferDone(const WMPortRecvCallback *arg, const CommPortMsg *msg);
void CommPort_OnSendDone(void *arg);

#ifdef __cplusplus
}
#endif

#endif
