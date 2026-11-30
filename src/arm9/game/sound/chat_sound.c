// flags: -O4,p
#include "include/nitro/mi/memory.h"
#include "include/melody.h"
#include "include/pen_sound.h"
#include "include/sound.h"

#pragma push
// Initialisation step: runs Melody_Init, clears the chat melody buffer
// (G_0239fe4c, through MI_CpuFill8) and the pen sound (G_0239fe38, through
// MIi_CpuClearFast), then sets up the pen sound's handle.
//
// The two fill helpers live in ARM code, so the ROM reaches them with `blx`
// where a Thumb-to-Thumb call would use `bl`. Both are relocation slots, so the
// encodings compare equal either way.

#pragma thumb on

void ChatSound_Init(void)
{
    Melody_Init();
    MI_CpuFill8(&G_0239fe4c, 0, sizeof(Melody));
    MIi_CpuClearFast(0, &G_0239fe38, sizeof(PenSound));
    NNS_SndHandleInit(&G_0239fe38.handle);
}
#pragma pop

void ChatSound_Update(void) {
    Sound_Main();
    Melody_Update();
}

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define PEN_SOUND_PEN 0xd
#define PEN_SOUND_ERASER 0xe

void PenSound_Start(int seq)
{
    G_0239fe38.frames = 0;
    NNS_SndArcPlayerStartSeqArc(&PenSound_0239fe38.handle, 0, seq);
    switch (seq) {
    case PEN_SOUND_PEN:
        G_0239fe38.gain = 2;
        break;
    case PEN_SOUND_ERASER:
        G_0239fe38.gain = 10;
        break;
    }
}
#pragma pop

void PenSound_Stop(void)
{
    NNS_SndPlayerStopSeq(&G_0239fe38.handle, 0);
}

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define PEN_SPEED_MAX 24
#define PEN_SPEED_SLOW 3
#define PEN_SPEED_MID 12
#define PEN_TRACKS_ALL 0xfff

/* Follows the pen speed (pixels moved this frame) with the scratch sound's volume and pitch. */
void PenSound_Update(int speed)
{
    int volume;
    int pitch;

    G_0239fe38.frames++;
    if (speed > PEN_SPEED_MAX) {
        speed = PEN_SPEED_MAX;
    }
    if (speed < PEN_SPEED_SLOW && G_0239fe38.frames >= 3) {
        volume = 0;
    } else {
        volume = (speed - PEN_SPEED_SLOW) * 3 + 0x40;
    }
    NNS_SndPlayerMoveVolume(&PenSound_0239fe38.handle, volume, 0);

    pitch = G_0239fe38.gain * ((speed - PEN_SPEED_MID) * 5);
    G_0239fe38.targetPitch = pitch;
    if (G_0239fe38.frames > 1) {
        pitch = G_0239fe38.pitch + (pitch - G_0239fe38.pitch) / 2;
    }
    G_0239fe38.pitch = pitch;
    NNS_SndPlayerSetTrackPitch(&PenSound_0239fe38.handle, PEN_TRACKS_ALL, pitch);
}
#pragma pop

#pragma push
// Copies melody into the chat screen's melody buffer and starts playing it.

#pragma thumb on

void ChatSound_PlayMelody(const Melody *melody)
{
    MI_CpuCopy8(melody, &G_0239fe4c, sizeof(Melody));
    Melody_Queue(&G_0239fe4c);
    Melody_StartQueued();
}
#pragma pop
