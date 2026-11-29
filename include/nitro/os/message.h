#ifndef NITRO_OS_MESSAGE_H
#define NITRO_OS_MESSAGE_H

// NitroSDK os/message: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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
