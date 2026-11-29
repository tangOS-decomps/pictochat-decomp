#ifndef SND_COMMAND_H
#define SND_COMMAND_H

// NitroSDK snd_command.c (ARM9 side of the sound command queue) and the
// snd_interface.c wrappers that build commands for the ARM7 sound driver.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_COMMAND_NOBLOCK 0
#define SND_COMMAND_BLOCK   1
#define SND_COMMAND_NUM     256
#define SND_PXI_FIFO_MESSAGE_BUFSIZE 8

typedef struct SNDCommand {
    struct SNDCommand *next;
    int id;
    u32 arg[4];
} SNDCommand;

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

// Shared with the ARM7 sound driver; read through DC_InvalidateRange.
typedef struct SNDSharedWork {
    volatile u32 finishCommandTag;
    volatile u32 playerStatus;
    volatile u16 channelStatus;
    volatile u16 captureStatus;
    volatile u32 padding[5];
    struct {
        volatile s16 variable[16];
        volatile u32 tickCounter;
    } player[16];
    volatile s16 globalVariable[16];
} SNDSharedWork;

typedef void (*SNDAlarmHandler)(void *arg);

typedef struct SNDAlarm {
    SNDAlarmHandler func;
    void *arg;
    u8 id;
} SNDAlarm;

#define SND_ALARM_NUM 8

extern SNDCommandState G_023c1960;
// sCommandMesgBuffer: lists handed to the ARM7, read back in order
extern SNDCommand *G_023c1984[SND_PXI_FIFO_MESSAGE_BUFSIZE + 1];
extern SNDCommand G_023c1c40[SND_COMMAND_NUM]; // sCommandArray
extern SNDSharedWork G_023c19c0;               // sSharedWork
extern SNDSharedWork *G_023c34a0;              // SNDi_SharedWork
extern SNDAlarm G_023c3440[SND_ALARM_NUM];     // sAlarm

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

SNDCommand *SND_AllocCommand(u32 flags);
void SND_PushCommand(SNDCommand *command);
BOOL SND_FlushCommand(u32 flags);
const SNDCommand *SND_RecvCommandReply(u32 flags);
void PushCommand_impl(int id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
BOOL SND_IsFinishedCommandTag(u32 tag);
int SND_CountFreeCommand(void);
int SND_CountReservedCommand(void);
int SND_CountWaitingCommand(void);
SNDCommand *SNDi_AllocCommand(void);
void SNDi_RequestCommandProc(void);
BOOL SNDi_IsCommandAvailable(void);
void SNDi_CallAlarmHandler(int alarmNo);
void SNDi_PxiFifoCallback(int tag, u32 data, BOOL err);
void SNDi_InitSharedWork(SNDSharedWork *work);
u32 SNDi_GetFinishedCommandTag(void);

void OS_SpinWaitSysCycles(u32 cycles);
void DC_FlushRange(const void *start, u32 size);
void DC_InvalidateRange(void *start, u32 size);

#ifdef __cplusplus
}
#endif

#endif // SND_COMMAND_H
