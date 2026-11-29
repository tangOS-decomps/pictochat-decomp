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

typedef struct OSContext {
    u32 cpsr;                   // 0x00
    u32 r[13];                  // 0x04
    u32 sp;                     // 0x38
    u32 lr;                     // 0x3c
    u32 pc_plus4;               // 0x40
    u32 sp_svc;                 // 0x44
    u8 cp[0x1c];                // 0x48: divider/sqrt unit state
} OSContext;

#define HW_PSR_IRQ_DISABLE 0x80

struct OSThread {
    OSContext context;          // 0x00: saved registers
    u32 state;                  // 0x64
    OSThread *next;             // 0x68: in the all-threads list, by priority
    u32 id;                     // 0x6c
    u32 priority;               // 0x70
    void *profiler;             // 0x74
    OSThreadQueue *queue;       // 0x78: queue it is sleeping on
    OSThreadLink link;          // 0x7c: place in that queue
    OSMutex *mutex;             // 0x84: mutex it is waiting for
    OSMutexQueue mutexQueue;    // 0x88: mutexes it holds
    void *stackTop;             // 0x90
    void *stackBottom;          // 0x94
    u32 stackWarningOffset;     // 0x98
    OSThreadQueue joinQueue;    // 0x9c: threads waiting for this one to end
    void *specific[3];          // 0xa4
    void *alarmForSleep;        // 0xb0
    void (*destructor)(void *arg);  // 0xb4
    void *userParameter;        // 0xb8
    s32 systemErrno;            // 0xbc
};

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

typedef struct OSThreadInfo {
    u16 isNeedRescheduling;     // 0x00
    u16 irqDepth;               // 0x02
    OSThread *current;          // 0x04
    OSThread *list;             // 0x08: every thread, highest priority first
    OSSwitchThreadCallback switchCallback;     // 0x0c
} OSThreadInfo;

// The file-local data of os_thread.c, as one block (the code addresses it
// from the block start).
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
#define OSi_ThreadIdCount G_023c07c4.threadIdCount
#define OSi_ThreadInfo G_023c07c4.threadInfo
#define OSi_SystemCallbackInSwitchThread G_023c07c4.systemCallbackInSwitchThread
#define OSi_RescheduleCount G_023c07c4.rescheduleCount
#define OSi_CurrentThreadPtr G_023c07c4.currentThreadPtr
#define OSi_IsThreadInitialized G_023c07c4.isThreadInitialized
#define OSi_StackForDestructor G_023c07c4.stackForDestructor
#define OSi_IdleThread G_023c07c4.idleThread
#define OSi_LauncherThread G_023c07c4.launcherThread
#define OSi_IdleThreadStack G_023c07c4.idleThreadStack

enum {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
};

#define OS_PROCMODE_IRQ 0x12

// Guard words at both ends of every thread stack.
#define OSi_STACK_CHECKNUM_BOTTOM 0xfddb597d
#define OSi_STACK_CHECKNUM_TOP 0x7bf9dd5b

// Other files reach OSi_ThreadInfo through its own (global) symbol rather
// than through the os_thread.c block.
extern OSThreadInfo G_023c07e0;

static inline OSThread *OS_GetCurrentThread(void)
{
    return G_023c07e0.current;
}

u32 ARMProcessorMode(void);     // OS_GetProcMode
int OS_SaveContext(OSContext *context);
void OS_LoadContext(OSContext *context);
void OS_InitContext(OSContext *context, void (*newpc)(void *), void *newsp);
u32 OS_DisableScheduler(void);
u32 OS_EnableScheduler(void);
void OSi_TerminateAfterExitHook(void);        // OS_Terminate

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread);
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue);
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue);
void OSi_InsertThreadToList(OSThread *thread);
void OSi_RemoveThreadFromList(OSThread *thread);
void OSi_RescheduleThread(void);
void OS_ExitThread(void);
void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg);
void OSi_ExitThread(void *arg);
void OSi_ExitThread_Destroy(void);
void OS_SleepThread(OSThreadQueue *queue);
void OS_WakeupThread(OSThreadQueue *queue);
void OS_WakeupThreadDirect(OSThread *thread);
void OS_RescheduleThread(void);
void OS_InitThread(void);
void OS_InitMutex(OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(OSMutex *mutex);
void OSi_UnlockAllMutex(OSThread *thread);
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex);
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback);
void FUN_02331080(void *arg);   // OSi_IdleThreadProc (no symbols.txt row)
void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(void *));
void FUN_02337440(u32 value, void *dst, u32 size);      // MIi_CpuClear32
OSThread *OS_SelectThread(void);
int OS_SetThreadPriority(OSThread *thread, u32 prio);

#ifdef __cplusplus
}
#endif

#endif // OS_THREAD_H
