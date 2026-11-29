#ifndef OS_THREAD_H
#define OS_THREAD_H

// NitroSDK os_thread.c: threads, their run queues and the mutexes they hold.
// Both CPUs link their own copy of os_thread.c. The structures are the same
// except that the ARM9 context also saves the divider/sqrt unit, so every
// OSThread field after the context sits 0x1c higher on the ARM9; the file
// statics block differs in place and order (see OSThreadStatics below).

#include "include/os_irq.h"
#include "include/nitro/cp/context.h"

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
    OSMutexLink link;           // 0x10: place in the owner's mutexQueue
};

typedef struct OSContext {
    u32 cpsr;                   // 0x00
    u32 r[13];                  // 0x04
    u32 sp;                     // 0x38
    u32 lr;                     // 0x3c
    u32 pc_plus4;               // 0x40
    u32 sp_svc;                 // 0x44
#ifndef SDK_ARM7
    CPContext cp_context;       // 0x48: divider/sqrt unit state (ARM9 only)
#endif
} OSContext;

#define HW_PSR_IRQ_DISABLE 0x80

// Offsets are ARM9 / ARM7.
struct OSThread {
    OSContext context;          // 0x00: saved registers
    u32 state;                  // 0x64 / 0x48
    OSThread *next;             // 0x68 / 0x4c: in the all-threads list, by priority
    u32 id;                     // 0x6c / 0x50
    u32 priority;               // 0x70 / 0x54
    void *profiler;             // 0x74 / 0x58
    OSThreadQueue *queue;       // 0x78 / 0x5c: queue it is sleeping on
    OSThreadLink link;          // 0x7c / 0x60: place in that queue
    OSMutex *mutex;             // 0x84 / 0x68: mutex it is waiting for
    OSMutexQueue mutexQueue;    // 0x88 / 0x6c: mutexes it holds
    u32 stackTop;               // 0x90 / 0x74: lowest address of the stack
    u32 stackBottom;            // 0x94 / 0x78: one past its highest address
    u32 stackWarningOffset;     // 0x98 / 0x7c
    OSThreadQueue joinQueue;    // 0x9c / 0x80: threads waiting for this one to end
    void *specific[3];          // 0xa4 / 0x88
    void *alarmForSleep;        // 0xb0 / 0x94
    void (*destructor)(void *arg);  // 0xb4 / 0x98
    void *userParameter;        // 0xb8 / 0x9c
    s32 systemErrno;            // 0xbc / 0xa0
};

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

typedef struct OSThreadInfo {
    u16 isNeedRescheduling;     // 0x00
    u16 irqDepth;               // 0x02
    OSThread *current;          // 0x04
    OSThread *list;             // 0x08: every thread, highest priority first
    OSSwitchThreadCallback switchCallback;     // 0x0c
} OSThreadInfo;

enum {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
};

#define OS_PROCMODE_IRQ 0x12

#ifdef SDK_ARM7

// The file-local data of the ARM7 os_thread.c, as one block at 0x03804f68
// (the code addresses it from the block start).
typedef struct OSThreadStatics {
    OSSwitchThreadCallback systemCallbackInSwitchThread;   // 0x00
    u32 rescheduleCount;        // 0x04: nonzero while rescheduling is held off
    OSThread **currentThreadPtr;    // 0x08
    u32 isThreadInitialized;    // 0x0c
    u32 unk_10;
    void *stackForDestructor;   // 0x14
    s32 threadIdCount;          // 0x18
    OSThreadInfo threadInfo;    // 0x1c
    u8 idleThreadStack[0x88];   // 0x2c
    OSThread idleThread;        // 0xb4
    OSThread launcherThread;    // 0x158
} OSThreadStatics;

extern OSThreadStatics G_03804f68;
#define OSi_ThreadStatics G_03804f68

// Some functions reach OSi_ThreadInfo and the idle stack through their own
// symbols rather than through the block.
extern OSThreadInfo G_03804f84;
extern u8 G_03804f94[0x88];

// Guard words at both ends of every thread stack.
#define OSi_STACK_CHECKNUM_BOTTOM 0xd73bfdf7
#define OSi_STACK_CHECKNUM_TOP 0xfbdd37bb

#else

// The file-local data of the ARM9 os_thread.c, as one block (the code
// addresses it from the block start).
typedef struct OSThreadStatics {
    OSSwitchThreadCallback systemCallbackInSwitchThread;   // 0x00
    u32 rescheduleCount;        // 0x04: nonzero while rescheduling is held off
    OSThread **currentThreadPtr;    // 0x08
    u32 isThreadInitialized;    // 0x0c
    u32 unk_10;
    void *stackForDestructor;   // 0x14
    s32 threadIdCount;          // 0x18
    OSThreadInfo threadInfo;    // 0x1c
    OSThread idleThread;        // 0x2c
    OSThread launcherThread;    // 0xec
    u32 idleThreadStack[0xc8 / sizeof(u32)];   // 0x1ac
} OSThreadStatics;

extern OSThreadStatics G_023c07c4;
#define OSi_ThreadStatics G_023c07c4

// Other files reach OSi_ThreadInfo through its own (global) symbol rather
// than through the os_thread.c block.
extern OSThreadInfo G_023c07e0;

// Guard words at both ends of every thread stack.
#define OSi_STACK_CHECKNUM_BOTTOM 0xfddb597d
#define OSi_STACK_CHECKNUM_TOP 0x7bf9dd5b

static inline OSThread *OS_GetCurrentThread(void)
{
    return G_023c07e0.current;
}

#endif // SDK_ARM7

#define OSi_ThreadIdCount OSi_ThreadStatics.threadIdCount
#define OSi_ThreadInfo OSi_ThreadStatics.threadInfo
#define OSi_SystemCallbackInSwitchThread OSi_ThreadStatics.systemCallbackInSwitchThread
#define OSi_RescheduleCount OSi_ThreadStatics.rescheduleCount
#define OSi_CurrentThreadPtr OSi_ThreadStatics.currentThreadPtr
#define OSi_IsThreadInitialized OSi_ThreadStatics.isThreadInitialized
#define OSi_StackForDestructor OSi_ThreadStatics.stackForDestructor
#define OSi_IdleThread OSi_ThreadStatics.idleThread
#define OSi_LauncherThread OSi_ThreadStatics.launcherThread
#define OSi_IdleThreadStack OSi_ThreadStatics.idleThreadStack

OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);
void OS_ExitThread(void);
void OS_WakeupThreadDirect(OSThread *thread);
void OS_RescheduleThread(void);
void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *));
OSThread *OS_SelectThread(void);
int OS_SetThreadPriority(OSThread *thread, u32 prio);

#ifdef __cplusplus
}
#endif

#endif // OS_THREAD_H
