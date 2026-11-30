#ifndef NITRO_SND_COMMON_WORK_H
#define NITRO_SND_COMMON_WORK_H

// NitroSDK snd/common/work.h: the block the ARM7 driver writes status into for
// the ARM9 to read (SNDSharedWork), and on the ARM7 the driver's own work area.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_PLAYER_VARIABLE_NUM 16
#define SND_GLOBAL_VARIABLE_NUM 16

// Shared with the ARM7 sound driver; read through DC_InvalidateRange.
typedef struct SNDSharedWork {
    vu32 finishCommandTag;      // 0x00
    vu32 playerStatus;          // 0x04: bit per playing sequence player
    vu16 channelStatus;         // 0x08
    vu16 captureStatus;         // 0x0a
    vu32 padding[5];            // 0x0c
    struct {
        vs16 variable[SND_PLAYER_VARIABLE_NUM];     // 0x00
        vu32 tickCounter;                           // 0x20
    } player[16];               // 0x20
    vs16 globalVariable[SND_GLOBAL_VARIABLE_NUM];   // 0x260
} SNDSharedWork;

#ifdef SDK_ARM7
#include "include/nitro/snd/common/exchannel.h"
#include "include/nitro/snd/common/seq.h"
#include "include/nitro/snd/common/alarm.h"

// SNDi_Work. The linker splits it into several symbols, so code reaches the
// channels and alarms through one base address and the players through another.
typedef struct SNDWork {
    SNDExChannel channel[SND_CHANNEL_NUM];  // 0x000
    SNDPlayer player[SND_PLAYER_NUM];       // 0x540
    SNDTrack track[SND_TRACK_NUM];          // 0x780
    SNDAlarm alarm[SND_ALARM_NUM];          // 0xf80
} SNDWork;
#endif

void SNDi_InitSharedWork(SNDSharedWork *work);

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_WORK_H
