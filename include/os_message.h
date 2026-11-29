#ifndef OS_MESSAGE_H
#define OS_MESSAGE_H

// NitroSDK os_message.c: fixed-size ring buffers of one-word messages that
// threads can block on.

#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *OSMessage;

typedef struct OSMessageQueue {
    OSThreadQueue queueSend;    // 0x00: threads waiting for free space
    OSThreadQueue queueReceive; // 0x08: threads waiting for a message
    OSMessage *msgArray;        // 0x10
    s32 msgCount;               // 0x14
    s32 firstIndex;             // 0x18
    s32 usedCount;              // 0x1c
} OSMessageQueue;

#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK 1

s32 _s32_div_f(s32 a, s32 b);   // returns the remainder in r1

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount);
int OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);
int OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags);
int OS_JamMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);

#ifdef __cplusplus
}
#endif

#endif // OS_MESSAGE_H
