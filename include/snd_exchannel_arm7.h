// Sound extended-channel state of the ARM7 NitroSDK sound driver. The structs
// (SNDExChannel, SNDLfo, SNDTrack, SNDPlayer) are in include/nitro/snd/common/.
#ifndef SND_EXCHANNEL_ARM7_H
#define SND_EXCHANNEL_ARM7_H

#include "include/nitro/snd/snd.h"

#define SND_LOCK_IMPLIED_ALLOC_CHANNEL (1 << 0)

// exchannel.c's lock masks: weak locks only keep the sequencer from
// allocating a channel, hard locks also keep it from being stolen.
typedef struct SNDiChannelLocks {
    u32 weakLockChannel;        // 0x00
    u32 lockChannel;            // 0x04
} SNDiChannelLocks;

extern SNDiChannelLocks G_03805814;
// SNDi_Work. Its channels and alarms are reached from this symbol; the players
// and tracks have symbols of their own (snd_seq_player_arm7.h).
extern SNDWork G_0380583c;
#define SNDi_Work G_0380583c

// exchannel.c statics, here with symbols of their own.
void SndEx_StartChannel(SNDExChannel *chp, s32 length);    // StartExChannel
u16 SndEx_CalcDecayCoeff(int value);                        // CalcDecayCoeff

#endif
