// decomp: module=unk_autoload_0 addr=0x02320994 name=Sound_IsBusy
#include "include/sound.h"
#include "include/nitro/snd/snd.h"

extern u16 NNS_SndPlayerCountPlayingSeqByPlayerNo(int player);

BOOL Sound_IsBusy(void)
{
    int player = 0;
    int playing = 0;

    for (; player < SOUND_PLAYER_COUNT; player++) {
        playing += NNS_SndPlayerCountPlayingSeqByPlayerNo(player);
    }

    if ((SND_GetChannelStatus() & 0xFFF5) || playing) {
        return TRUE;
    }
    return FALSE;
}
