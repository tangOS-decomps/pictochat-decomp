#ifndef COMM_SEND_QUEUE_H
#define COMM_SEND_QUEUE_H

#include "include/comm_state.h"

#ifdef __cplusplus
extern "C" {
#endif

/* CommSendQueue: port sends waiting for WM_SetMPDataToPortEx (G_023bd878,
   a CommRing of CommSendItem). One send is in flight at a time. */

/* callback runs when the send completes; it travels to WM as the send's arg. */
BOOL CommSendQueue_Add(u16 port, void *data, u16 size, u16 aidMask, WMCallbackFunc callback);
void CommSendQueue_Init(void);
void CommSendQueue_Release(void);
void CommSendQueue_Clear(void);
BOOL CommSendQueue_IsIdle(void);
void CommSendQueue_Pump(void);
void CommSendQueue_OnSent(void *arg);

#ifdef __cplusplus
}
#endif

#endif
