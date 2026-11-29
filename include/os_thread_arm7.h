// Thread structures of the ARM7 NitroSDK OS, as laid out in this binary.
#ifndef OS_THREAD_ARM7_H
#define OS_THREAD_ARM7_H

#include "include/os_irq.h"   // OSThreadQueue

typedef struct OSContext {
    unsigned int cpsr;
    unsigned int r[13];
    unsigned int sp;
    unsigned int lr;
    unsigned int pc_plus4;
    unsigned int sp_svc;
} OSContext;

typedef struct OSThread {
    OSContext context;                 /* +0x00 */
    unsigned int state;                /* +0x48 */
    struct OSThread *next;             /* +0x4c */
    unsigned int id;                   /* +0x50 */
    unsigned int priority;             /* +0x54 */
    void *profiler;                    /* +0x58 */
    OSThreadQueue *queue;              /* +0x5c */
    struct OSThread *linkPrev;         /* +0x60 */
    struct OSThread *linkNext;         /* +0x64 */
    void *mutex;                       /* +0x68 */
    void *mutexQueueHead;              /* +0x6c */
    void *mutexQueueTail;              /* +0x70 */
    unsigned int stackTop;             /* +0x74 */
    unsigned int stackBottom;          /* +0x78 */
    unsigned int stackWarningOffset;   /* +0x7c */
    OSThreadQueue joinQueue;           /* +0x80 */
    void *specific[3];                 /* +0x88 */
    void *alarmForSleep;               /* +0x94 */
    void (*destructor)(void *);        /* +0x98 */
    void *userParameter;               /* +0x9c */
    int systemErrno;                   /* +0xa0 */
} OSThread;

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

typedef struct OSMutexQueue {
    struct OSMutex *head;
    struct OSMutex *tail;
} OSMutexQueue;

typedef struct OSThreadInfo {
    unsigned short isNeedRescheduling;
    unsigned short irqDepth;
    OSThread *current;
    OSThread *list;
    void *switchCallback;
} OSThreadInfo;

typedef void *OSMessage;

typedef struct OSMessageQueue {
    OSThreadQueue queueSend;           /* +0x00 */
    OSThreadQueue queueReceive;        /* +0x08 */
    OSMessage *msgArray;               /* +0x10 */
    int msgCount;                      /* +0x14 */
    int firstIndex;                    /* +0x18 */
    int usedCount;                     /* +0x1c */
} OSMessageQueue;

#define OS_MESSAGE_BLOCK            1

typedef struct OSMutex {
    OSThreadQueue queue;               /* +0x00 */
    OSThread *thread;                  /* +0x08 */
    int count;                         /* +0x0c */
    struct OSMutex *linkNext;          /* +0x10 */
    struct OSMutex *linkPrev;          /* +0x14 */
} OSMutex;

#define OS_THREAD_STATE_WAITING     0
#define OS_THREAD_STATE_READY       1
#define OSi_STACK_CHECKNUM_BOTTOM   0xd73bfdf7
#define OSi_STACK_CHECKNUM_TOP      0xfbdd37bb

/* The os_thread file statics, one block at 0x03804f68. */
typedef struct OSiThreadStatics {
    unsigned int unk00;
    unsigned int unk04;
    OSThread **currentThreadPtr;       /* +0x08 */
    int isThreadInitialized;           /* +0x0c */
    unsigned int unk10;
    unsigned int unk14;
    unsigned int threadIdCount;        /* +0x18 */
    OSThreadInfo threadInfo;           /* +0x1c */
    unsigned char idleThreadStack[0x88]; /* +0x2c */
    OSThread idleThread;               /* +0xb4 */
    OSThread launcherThread;           /* +0x158 */
} OSiThreadStatics;

extern OSiThreadStatics G_03804f68;
extern unsigned char G_03804f94[0x88];   /* the idle thread's stack (inside the block above) */

#endif
