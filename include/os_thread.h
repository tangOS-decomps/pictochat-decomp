#ifndef OS_THREAD_H
#define OS_THREAD_H

// NitroSDK os_thread.c: threads, their run queues and the mutexes they hold.

#include "include/os_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadLink {
    OSThread *prev;
    OSThread *next;
} OSThreadLink;

typedef struct OSMutexLink {
    OSMutex *next;
    OSMutex *prev;
} OSMutexLink;

typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;        // 0x00: threads waiting for it
    OSThread *thread;           // 0x08: owner
    s32 count;                  // 0x0c
    OSMutexLink link;           // 0x10
};

struct OSThread {
    u8 context[0x64];           // 0x00: saved registers
    u32 state;                  // 0x64
    OSThread *next;             // 0x68: in the all-threads list, by priority
    u32 id;                     // 0x6c
    u32 priority;               // 0x70
    void *profiler;             // 0x74
    OSThreadQueue *queue;       // 0x78: queue it is sleeping on
    OSThreadLink link;          // 0x7c: place in that queue
    OSMutex *mutex;             // 0x84: mutex it is waiting for
    OSMutexQueue mutexQueue;    // 0x88: mutexes it holds
};

typedef struct OSThreadInfo {
    u16 isNeedRescheduling;     // 0x00
    u16 irqDepth;               // 0x02
    OSThread *current;          // 0x04
    OSThread *list;             // 0x08: every thread, highest priority first
    void *switchCallback;       // 0x0c
} OSThreadInfo;

// The file-local data of os_thread.c, as one block (the code addresses it
// from the block start).
typedef struct OSThreadStatics {
    u8 unk_00[0x18];
    s32 threadIdCount;          // 0x18
    OSThreadInfo threadInfo;    // 0x1c
} OSThreadStatics;

extern OSThreadStatics G_023c07c4;
#define OSi_ThreadIdCount G_023c07c4.threadIdCount
#define OSi_ThreadInfo G_023c07c4.threadInfo

#ifdef __cplusplus
}
#endif

#endif // OS_THREAD_H
