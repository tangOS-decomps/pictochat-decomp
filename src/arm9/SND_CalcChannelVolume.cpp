//cpp
// decomp: module=unk_autoload_0 addr=0x02337f4c name=SND_CalcChannelVolume
// Converts a decibel level (-723..0) into the channel volume byte plus the
// extra right-shift the mixer applies for very quiet levels.

#include "include/game_common.h"

#pragma thumb on

extern "C" {

#define SND_VOL_DB_MIN (-723)

extern const u8 G_0233aa54[]; // decibel-to-volume table, -SND_VOL_DB_MIN + 1 entries

u16 SND_CalcChannelVolume(int dB)
{
    int vol;
    int shift;

    if (dB < SND_VOL_DB_MIN) {
        dB = SND_VOL_DB_MIN;
    } else if (dB > 0) {
        dB = 0;
    }

    vol = G_0233aa54[dB - SND_VOL_DB_MIN];

    if (dB < -240) {
        shift = 3;
    } else if (dB < -120) {
        shift = 2;
    } else if (dB < -60) {
        shift = 1;
    } else {
        shift = 0;
    }

    return (u16)((shift << 8) | vol);
}

}
