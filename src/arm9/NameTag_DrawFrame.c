// decomp: module=unk_autoload_0 addr=0x02327dac name=NameTag_DrawFrame
#include "include/chat_scene.h"
#include "include/sprite_anim.h"
#include "include/draw_canvas.h"
#include "include/oam_buffer.h"
#include "include/text_sprite.h"

#pragma thumb on
#pragma optimize_for_size on

#define NAME_TAG_BUTTON 0xf

typedef struct {
    u32 frame[3];
} NameTagFrames;

extern const NameTagFrames G_0233a0fc;

void NameTag_DrawFrame(void)
{
    NameTagFrames frames;
    int i;
    OamBuffer *buffer;
    int x;

    frames = G_0233a0fc;
    G_023a060c.palette = 6;
    FUN_023210c8(&G_023a060c, 0, 0, 0, 0);
    for (i = 0; i < sizeof(frames.frame) / sizeof(frames.frame[0]); i++) {
        buffer = Oam_GetSubBuffer();
        x = NameTag_GetExtraWidth(G_023a060c.width, i);
        OamBuffer_AddSpriteAtWithPalette(buffer, G_0235ed70, &G_0233b5cc, frames.frame[i], x, 0,
                                         ButtonPanel_GetButtonFrame(NAME_TAG_BUTTON, TRUE));
    }
}
