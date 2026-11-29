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

extern SNDCommandState G_023c1960;
// sCommandMesgBuffer: lists handed to the ARM7, read back in order
extern SNDCommand *G_023c1984[SND_PXI_FIFO_MESSAGE_BUFSIZE + 1];
extern SNDCommand G_023c1c40[SND_COMMAND_NUM]; // sCommandArray
extern u8 G_023c19c0[];                        // sSharedWork
extern void *G_023c34a0;                       // SNDi_SharedWork

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

SNDCommand *SND_AllocCommand(u32 flags);
void SND_PushCommand(SNDCommand *command);
BOOL SND_FlushCommand(u32 flags);
const SNDCommand *SND_RecvCommandReply(u32 flags);
void PushCommand_impl(int id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);

#ifdef __cplusplus
}
#endif

#endif // SND_COMMAND_H
