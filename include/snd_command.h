#ifndef SND_COMMAND_H
#define SND_COMMAND_H

// NitroSDK snd_command.c (ARM9 side of the sound command queue) and the
// snd_interface.c wrappers that build commands for the ARM7 sound driver.

#include "include/game_common.h"
#include "include/nitro/snd/snd.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_COMMAND_NUM     256
#define SND_PXI_FIFO_MESSAGE_BUFSIZE 8

// snd_command.c keeps these file-static, so the compiler reaches them
// through one base address (0x023c1960); the struct reproduces that layout.
typedef struct SNDCommandState {
    SNDCommand *freeList;
    u32 finishedTag;
    SNDCommand *reserveList;
    SNDCommand *reserveListEnd;
    SNDCommand *freeListEnd;
    int queueRead;
    int queueWrite;
    int waitingCount;
    u32 currentTag;
} SNDCommandState;

// snd_alarm.c's AlarmCallbackInfo: the ARM9 half of each sound alarm.
typedef struct SNDiAlarmCallbackInfo {
    SNDAlarmHandler func;
    void *arg;
    u8 id;
} SNDiAlarmCallbackInfo;

extern SNDCommandState G_023c1960;
// sCommandMesgBuffer: lists handed to the ARM7, read back in order
extern SNDCommand *G_023c1984[SND_PXI_FIFO_MESSAGE_BUFSIZE + 1];
extern SNDCommand G_023c1c40[SND_COMMAND_NUM]; // sCommandArray

// sCommandArray sits 0x2e0 bytes into the block that starts with the command
// state. SND_CommandInit addresses its last entry through that block, which
// gives the ROM's split constant (base+0x1a80, then +0x48).
typedef struct SNDCommandBlock {
    SNDCommandState state;
    u8 unk_24[0x2e0 - sizeof(SNDCommandState)];
    SNDCommand commandArray[SND_COMMAND_NUM];   // = G_023c1c40
} SNDCommandBlock;
#define SNDi_CommandBlock (*(SNDCommandBlock *)&G_023c1960)
extern SNDSharedWork G_023c19c0;               // sSharedWork
extern SNDSharedWork *G_023c34a0;              // SNDi_SharedWork
extern SNDiAlarmCallbackInfo G_023c3440[SND_ALARM_NUM];     // sAlarm

// snd_main.c statics: SND_Init's once flag and the mutex SNDi_LockMutex takes.
extern BOOL G_023c1930;                         // sInitialized
extern OSMutex G_023c1934;                      // sSndMutex

// snd_interface.c's static helper: one command with four arguments.
void PushCommand_impl(int id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);

#ifdef __cplusplus
}
#endif

#endif // SND_COMMAND_H
