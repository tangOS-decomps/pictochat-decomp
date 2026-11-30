// File-local data of the ARM7 sound driver's main.c: the sound thread, the
// stack it runs on, its message queue and the periodic alarm that feeds it.
#ifndef SND_MAIN_ARM7_H
#define SND_MAIN_ARM7_H

#include "include/nds/types.h"
#include "include/os_thread.h"
#include "include/os_message.h"
#include "include/os_alarm.h"

#define SND_THREAD_STACK_SIZE 0x400

extern BOOL G_03805300;                                     // SND_CreateThread has run
extern OSThread G_03805370;                                 // sndThread
extern u64 G_03805414[SND_THREAD_STACK_SIZE / sizeof(u64)]; // sndStack
extern OSMessage G_03805304[8];                             // sndMesgBuffer
extern OSMessageQueue G_03805324;                           // sndMesgQueue
extern OSAlarm G_03805344;                                  // sndAlarm
#define SNDi_ThreadCreated G_03805300
#define SNDi_Thread G_03805370
#define SNDi_ThreadStack G_03805414
#define SNDi_MesgBuffer G_03805304
#define SNDi_MesgQueue G_03805324
#define SNDi_Alarm G_03805344

// Messages to the sound thread.
#define SND_MESSAGE_PERIODIC 1
#define SND_MESSAGE_WAKEUP_THREAD 2

// The per-message steps of the sound thread (SNDi_ThreadProc), not matched yet,
// so still named by address; the comment is the step in the SDK's SndThread
// that sits at that point of the loop.
void FUN_022c9c48(void);                    // SND_CommandProc
void FUN_022c86b4(BOOL doPeriodicProc);     // SND_SeqMain
void FUN_022c7e7c(BOOL doPeriodicProc);     // SND_ExChannelMain

#endif
