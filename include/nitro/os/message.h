#ifndef NITRO_OS_MESSAGE_H
#define NITRO_OS_MESSAGE_H

// NitroSDK os_message: message queues threads send to and wait on.

#include "include/nds/types.h"
#include "include/os_message.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount);
int OS_ReadMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags);
int OS_JamMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);
int OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags);
int OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_MESSAGE_H
