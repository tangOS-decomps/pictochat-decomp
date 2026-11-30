// ARM7 functions called by address.
//
// Three kinds of code are reached this way, so their symbols still carry the
// address (one name per address; the comment says what the function is):
//
// - 0x037f8000+: the ARM7 binary copies its OS/MI/PXI/SND/WL code from its
//   load address 0x022c0000+ into WRAM at start-up (autoload; run address =
//   load address + 0x01537a90). Code that is not copied calls that code at its
//   run address, and passes callbacks by it. Each of these is a matched
//   function; the comment gives its name.
// - 0x022c0000-0x022c7fff: the linker's veneers between Thumb and ARM code
//   (Thumb-to-ARM ones in front of their Thumb callers, ARM-to-Thumb ones
//   parked right after the ARM function that uses them). A call through a
//   veneer relocates to the veneer, not to the function, so the veneer keeps
//   its address name; it carries the target's SDK signature and the comment
//   names the target (read from the veneer's literal word in the ROM).
// - 0x037c0000-0x037d2000 and 0x02300000+: code that is not in this ROM
//   image (no bytes to compare), called directly or passed as a callback. The
//   names in the comments are what the calls look like (arguments, how the
//   result is used), not proven.
#ifndef OS_WRAM_ARM7_H
#define OS_WRAM_ARM7_H

#include "include/nds/types.h"
#include "include/os_irq.h"
#include "include/os_thread.h"
#include "include/os_message.h"
#include "include/os_alarm.h"
#include "include/os_valarm.h"
#include "include/os_alloc.h"
#include "include/os_spinlock.h"
#include "include/pxi_fifo.h"
#include "include/os_arena.h"
#include "include/sp_main.h"

#ifdef __cplusplus
extern "C" {
#endif

// Boot code that runs at its load address. The block from 0x022c0248 is
// copied to 0x0380f600 (so Boot_CopyWords runs at 0x0380f604 and Reset_DoBoot
// at 0x0380f820).
// FUN_022c0248 is the zero word in front of Boot_CopyWords: it runs as a no-op
// and falls through into the word copy (Reset_ClearMemory, Reset_InitSystemArea).
void FUN_022c0248(void *src, void *dst, u32 size);
void FUN_022c029c(void *src, void *dst, u32 size);  // Thumb-to-ARM veneer to 0x0380f600: the same no-op word + Boot_CopyWords, copied

// Thumb-to-ARM veneers (bx pc; nop; ldr pc, =target) for NitroSpMain and the
// other Thumb code in the load image.
void FUN_022c0940(void);                // OS_Init
void FUN_022c094c(void);                // OS_InitTick
void FUN_022c0958(void);                // OS_InitAlarm
void FUN_022c0964(OSArenaId id, void *newLo);   // OS_SetArenaLo
void FUN_022c0970(OSArenaId id, void *newHi);   // OS_SetArenaHi
void *FUN_022c097c(OSArenaId id, void *arenaStart, void *arenaEnd, int maxHeaps);   // OS_InitAlloc
void *FUN_022c0988(OSArenaId id);       // OS_GetArenaHi
void *FUN_022c0994(OSArenaId id);       // OS_GetArenaLo
OSHeapHandle FUN_022c09a0(OSArenaId id, void *start, void *end);    // OS_CreateHeap
void FUN_022c09ac(void);                // OS_Terminate
OSHeapHandle FUN_022c09b8(OSArenaId id, OSHeapHandle heap);         // OS_SetCurrentHeap
s32 FUN_022c09d4(void);                 // OS_GetLockID
void FUN_022c09e0(OSThread *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);  // OS_CreateThread
void FUN_022c09ec(OSIrqMask intrBit, OSIrqFunction function);       // OS_SetIrqFunction
OSIrqMask FUN_022c09f8(OSIrqMask intr); // OS_EnableIrqMask
u32 FUN_022c0a04(void);                 // OS_EnableInterrupts
void FUN_022c0a20(OSThread *thread);    // OS_WakeupThreadDirect
void FUN_022c0a2c(BOOL clear, OSIrqMask irqFlags);  // OS_WaitIrq
OSIrqMask FUN_022c0a38(OSIrqMask intr); // OS_SetIrqMask (FUN_022c4820)
void FUN_022c0a44(void);                // Reset_DoBoot, at its run address 0x0380f820
s32 FUN_022c0a98(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));  // OS_LockByWord
s32 FUN_022c0aa4(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));  // OS_UnlockByWord
void FUN_022c0bb0(u32 msec);            // OS_Sleep
void FUN_022c0bbc(OSThreadQueue *queue);    // OS_SleepThread
u32 FUN_022c6f28(void);                 // OS_DisableInterrupts
u32 FUN_022c6f34(u32 state);            // OS_RestoreInterrupts
BOOL FUN_022c7274(void);                // OS_IsTickAvailable
BOOL FUN_022c7280(void);                // OS_IsAlarmAvailable
void FUN_022c728c(OSAlarm *alarm);      // OS_CreateAlarm
OSTick FUN_022c7298(void);              // OS_GetTick
void FUN_022c72a4(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler, void *arg);  // OS_SetPeriodicAlarm
OSIrqMask FUN_022c7388(OSIrqMask intr); // OS_ResetRequestIrqMask (FUN_022c48e0)
void FUN_022c7394(u32 cycles);          // OS_SpinWait
void FUN_022c7c8c(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount);  // OS_InitMessageQueue
BOOL FUN_022c7c98(OSMessageQueue *mq, OSMessage *msg, s32 flags);         // OS_ReceiveMessage

// Thumb-to-ARM veneers NitroSpMain uses to reach code outside this image, in
// main memory (target in the comment). What they do is not known; the
// parameters are what NitroSpMain passes.
void FUN_022c08c0(SpSettings *settings);    // 0x02300d10: reads the settings
void FUN_022c08d0(SpSettings *settings);    // 0x02300d30: writes them back
void FUN_022c08e0(u32 *p);              // 0x02300bec
void FUN_022c08f0(u32 *p);              // 0x02300c78
void FUN_022c0900(u32 *p);              // 0x02300bac
void FUN_022c0910(u32 *p);              // 0x02300c38
void FUN_022c0920(u16 *p);              // 0x02300cc4
void FUN_022c0930(u32 *p);              // 0x02300d5c
void FUN_022c09c4(int id);              // 0x02300200
void FUN_022c0a10(OSHeapHandle heap);   // 0x023011cc

// ARM-to-Thumb veneers (ldr ip, =target; bx ip), each parked right after the
// ARM function that calls it.
void FUN_022c49bc(s32 count);           // SVC_WaitByLoop (OS_InitLock, OS_LockByWord, OS_LockCartridge)
void FUN_022c5540(void);                // SVC_Halt (OS_WaitIrq, OS_Terminate, OS_HaltForever, OSi_IdleThreadProc)
void FUN_022c59fc(void);                // PXI_Init (OS_Init)
void FUN_022c5a08(void);                // FUN_022cc4c0, not matched yet (OS_Init's last step)
void FUN_022c6e88(PXIFifoTag fifotag, PXIFifoCallback callback);   // PXI_SetFifoRecvCallback (OS_InitReset)
void FUN_022c6ed0(int code);            // FUN_022cc6bc, not matched yet (OS_Terminate's one-time notify)

// Functions in the load image that are still named by address.
void *FUN_022c0cec(const u32 *pattern, int count, int offset);   // pattern search for Main_PatchBootEntry (NULL = not found), not matched yet
void FUN_022c2518(void);                // what WlIntr_Dispatch runs for W_IF bit 0 (receive complete), not matched yet
OSIrqMask FUN_022c4820(OSIrqMask intr); // OS_SetIrqMask: replaces REG_IE, returns the old mask
u16 FUN_022c4854(void);                 // OS_DisableIrq out of line: clears REG_IME, returns the old value
OSIrqMask FUN_022c48e0(OSIrqMask intr); // OS_ResetRequestIrqMask: replaces REG_IF, returns the old value

// Run addresses of the autoloaded code (matched; the name is the function at
// run address - 0x01537a90).
void FUN_037f800c(void);                                    // NitroSpMain
void FUN_037f8540(PXIFifoTag tag, u32 data, BOOL err);      // Main_OnPxiCommand
void FUN_037f8580(void);                                    // Main_OnResetRequest
void FUN_037f858c(void);                                    // Main_VBlankIntr
void FUN_037f85b4(void *arg);                               // Main_RomLoadThread
void FUN_037f88d8(int cls, int id);                         // WlTask_Add
void FUN_037f9614(void);                                    // WlIntr_Dispatch
void FUN_037fb664(u32 usec, OSAlarmHandler handler);        // WlAlarm_WaitUsec
int FUN_037fb780(void);                                     // WlHw_WaitRfReady
void FUN_037fb7b8(s32 count);                               // SVC_WaitByLoop
void FUN_037fbf20(void);                                    // OS_IrqHandler_ThreadSwitch
void FUN_037fc048(int index);                               // OSi_IrqCallback
void FUN_037fc264(u32 timerNo, void (*callback)(void *), void *arg);    // OSi_EnterTimerCallback
void FUN_037fc3a4(PXIFifoTag tag, u32 data, BOOL err);  // FUN_022c4914: the OS tag's PXI callback (OSi_CommonCallback)
s32 FUN_037fc4a0(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);   // OSi_DoUnlockByWord
s32 FUN_037fc52c(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);   // OSi_DoTryLockByWord
s32 FUN_037fc5f0(u16 lockID);                               // OS_UnlockCartridge
void FUN_037fc63c(void);                                    // OSi_AllocateCartridgeBus
void FUN_037fc640(void);                                    // OSi_FreeCartridgeBus
void FUN_037fcc54(void *arg);                               // OSi_ExitThread
void FUN_037fcde0(OSThread *thread);                        // OS_WakeupThreadDirect
void FUN_037fcf74(void *arg);                               // OSi_SleepAlarmCallback
void FUN_037fcfc0(void *arg);                               // OSi_IdleThreadProc
int FUN_037fd140(OSMessageQueue *mq, OSMessage msg, s32 flags);  // OS_SendMessage
void FUN_037fda5c(void);                                    // OSi_ExceptionHandler
void FUN_037fdc84(void);                                    // OSi_CountUpTick
void FUN_037fe090(OSAlarm *alarm);                          // OS_CancelAlarm
void FUN_037fe118(void *arg);                               // OSi_AlarmHandler
void FUN_037fe354(OSVAlarm *alarm);                         // OS_CreateVAlarm
void FUN_037fe508(OSVAlarm *alarm);                         // OS_CancelVAlarm
void FUN_037fe5c8(void);                                    // OSi_VAlarmHandler
void FUN_037fea24(u16 data, void *destp, u32 size);         // MIi_CpuClear16
void FUN_037fea3c(const void *srcp, void *destp, u32 size); // MIi_CpuCopy16
void FUN_037fed40(void *arg);                               // PADi_XYButtonAlarmHandler
void FUN_037fed80(void);                                    // PXI_InitFifo
void FUN_037fef00(void);                                    // PXIi_HandlerRecvFifoNotEmpty
void FUN_037fefcc(u16 mask, u16 value);                     // EXIi_SetBitRcnt0L
void FUN_037ff65c(void *arg);                               // SNDi_AlarmCallback

// Code outside this image: callbacks in main memory.
void FUN_02306f48(void *arg);                       // V-alarm handlers (OSVAlarmHandler)
void FUN_023070ac(void *arg);
void FUN_0230716c(void *arg);
void FUN_02307284(void *arg);
void FUN_0230733c(void *arg);
int FUN_023018a0(u32 rssi);                         // link level of an average RSSI (WlRssi_GetAverage)
void FUN_0230bc88(void *arg);                       // the alarm handler WlHw_Wait waits with

// Code outside this image, in WRAM.
void FUN_037c5628(int cls, int id);                 // queues a WL task, like WlTask_Add
u32 FUN_037c56e0(int chan);
void FUN_037c583c(void *list, int item);
void *FUN_037c58fc(void *heap, int size);           // takes a block from a WL block pool
void FUN_037c5998(void *heap, void *block);         // frees a pool block
void FUN_037c5a18(void *a, void *b, int c);
void *FUN_037c5b10(void *node);                     // next node of a WL list
void FUN_037c5de8(void *heap, void *block);         // appends a block to a WL list
void FUN_037c5e70(void);
// WlMlme_Reset passes one value (0 or 1); four other callers pass nothing,
// and their bytes leave r0 as it happens to be. Its parameter list is
// unknown, so it is declared without one.
void FUN_037c6220();
void FUN_037c62c0(int n);
void FUN_037c7d3c(void);
void FUN_037c83b4(int cycles, void *arg);
void FUN_037c8430(void);
u32 FUN_037c849c(void);
u32 FUN_037c8a00(u32 a, u32 b);                     // a / b
void FUN_037c8f18(OSIrqMask mask, OSIrqFunction handler);   // OS_SetIrqFunction
u32 FUN_037c904c(u32 mask);                         // OS_EnableIrqMask / OS_SetIrqMask
u32 FUN_037c9084(u32 mask);                         // OS_DisableIrqMask
int FUN_037c939c(void);
void FUN_037c9818(void *a, void *b, int c, int d, int e, int f);
void FUN_037c9920(void);
void FUN_037c9b30(void *a);
void FUN_037c9b84(OSThread *thread, u32 prio);      // OS_SetThreadPriority
void FUN_037c9c2c(int code);
void FUN_037c9d2c(void);                            // OS_DisableScheduler
void FUN_037c9d64(void);                            // OS_EnableScheduler
int FUN_037c9e90(OSMessageQueue *mq, OSMessage msg, s32 flags);     // OS_SendMessage
int FUN_037c9f1c(OSMessageQueue *mq, void *msg, s32 flags);         // OS_ReceiveMessage
void FUN_037ca02c(OSMutex *mutex);                  // OS_InitMutex
void FUN_037ca044(OSMutex *mutex);                  // OS_LockMutex
void FUN_037ca0c8(OSMutex *mutex);                  // OS_UnlockMutex
void *FUN_037ca460(OSArenaId id, OSHeapHandle heap, u32 size);      // OS_AllocFromHeap
void FUN_037ca570(OSArenaId id, OSHeapHandle heap, void *ptr);      // OS_FreeToHeap
OSTick FUN_037caa3c(void);                          // OS_GetTick
BOOL FUN_037cabb0(void);                            // OS_IsAlarmAvailable
void FUN_037cabc0(OSAlarm *alarm);                  // OS_CreateAlarm
void FUN_037cacfc(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg);   // OS_SetAlarm
void FUN_037cad6c(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler, void *arg);    // OS_SetPeriodicAlarm
void FUN_037cade0(OSAlarm *alarm);                  // OS_CancelAlarm
void FUN_037cb0b8(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg);    // OS_SetVAlarm
void FUN_037cb258(OSVAlarm *alarm);                 // OS_CancelVAlarm
u32 FUN_037cb520(void);                             // OS_DisableInterrupts
u32 FUN_037cb534(u32 state);                        // OS_RestoreInterrupts
void FUN_037cb674(void);
void FUN_037cb774(u16 data, void *destp, u32 size); // MI_CpuFill16
void FUN_037cb78c(const void *srcp, void *destp, u32 size); // MI_CpuCopy16
void FUN_037cb7a8(u32 data, void *destp, u32 size); // MI_CpuFill32
void FUN_037cb7d4(u32 data, void *destp, u32 size);
void FUN_037cb820(void *destp, u8 data, u32 size);  // MI_CpuFill8
void FUN_037cb8b4(const void *srcp, void *destp, u32 size); // MI_CpuCopy8
void FUN_037d1464(void *buf);                       // WMSP_ReturnResult2Wm9: posts a reply to the ARM9
void *FUN_037d14bc(void);                           // WMSP_GetBuffer4Callback2Wm9: a reply buffer
u16 FUN_037d1510(u32 v);

#ifdef __cplusplus
}
#endif

#endif // OS_WRAM_ARM7_H
