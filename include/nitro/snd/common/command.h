#ifndef NITRO_SND_COMMON_COMMAND_H
#define NITRO_SND_COMMON_COMMAND_H

// NitroSDK snd/common/command.h: the command records the ARM9 queues and the
// ARM7 sound driver runs.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_COMMAND_NOBLOCK     0
#define SND_COMMAND_BLOCK       (1 << 0)
#define SND_COMMAND_IMMEDIATE   (1 << 1)

typedef struct SNDCommand {
    struct SNDCommand *next;    // 0x00
    int id;                     // 0x04
    u32 arg[4];                 // 0x08
} SNDCommand;

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_COMMAND_H
