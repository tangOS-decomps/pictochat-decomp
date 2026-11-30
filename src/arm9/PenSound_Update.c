// decomp: module=unk_autoload_0 addr=0x023278f0 name=PenSound_Update
#include "include/pen_sound.h"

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
