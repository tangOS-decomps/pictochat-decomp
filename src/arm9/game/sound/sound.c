// flags: -O4,p
#include "include/sound.h"
#include "include/snd_effect.h"
#include "include/nitro/snd/snd.h"

void Sound_Init(void)
{
    NNS_SndInit();
    SndEffect_Start(G_0236b7e0, SOUND_EFFECT_BUFFER_SIZE, 1);
    NNS_SndArcInitOnMemory(&G_0236b748, G_0233ff64);
    NNS_SndArcPlayerSetup(NULL);
    NNS_SndHandleInit(&G_0236b73c.handle);
}

void Sound_Main(void)
{
    NNS_SndMain();
}

void Sound_PlaySeq(int seq)
{
    NNS_SndArcPlayerStartSeqArc(&G_0236b73c.handle, 0, seq);
}

void Sound_StopAll(int fadeFrames)
{
    NNS_SndPlayerStopSeqAll(fadeFrames);
}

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

void Sound_RestartEffects(void)
{
    SndEffect_Stop();
    SndEffect_Start(G_0236b7e0, SOUND_EFFECT_BUFFER_SIZE, 1);
    if (G_0236b73c.state == SOUND_STATE_NONE) {
        G_0236b73c.state = SOUND_STATE_IDLE_WATCH;
    }
}

void Sound_StopEffects(void)
{
    G_0236b73c.state = SOUND_STATE_2;
    SndEffect_Stop();
}

void Sound_StartIdleWatch(void)
{
    G_0236b73c.state = SOUND_STATE_IDLE_WATCH;
}

extern void Sound_TickIdleWatch(void);

void Sound_Update(void)
{
    if (G_0236b73c.state == SOUND_STATE_IDLE_WATCH) {
        Sound_TickIdleWatch();
    }
}

#define SOUND_IDLE_GRACE_FRAMES 30
#define SOUND_IDLE_RESET_FRAMES 40

void Sound_TickIdleWatch(void)
{
    if (G_0236b73c.idleFrames < SOUND_IDLE_GRACE_FRAMES) {
        G_0236b73c.idleFrames++;
    }
    if (G_0236b73c.idleFrames >= SOUND_IDLE_GRACE_FRAMES) {
        if (!Sound_IsBusy()) {
            if (++G_0236b73c.idleFrames >= SOUND_IDLE_RESET_FRAMES) {
                Sound_RestartEffects();
                G_0236b73c.idleFrames = 0;
            }
        } else {
            G_0236b73c.idleFrames = SOUND_IDLE_GRACE_FRAMES;
        }
    }
}
