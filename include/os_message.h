#ifndef OS_MESSAGE_H
#define OS_MESSAGE_H

// NitroSDK os_message.c: fixed-size ring buffers of one-word messages that
// threads can block on.

#include "include/os_thread.h"

#ifndef SDK_ARM7   // the ARM7 message queue lives in os_thread_arm7.h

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


#ifdef __cplusplus
}
#endif

#endif // SDK_ARM7

#endif // OS_MESSAGE_H
