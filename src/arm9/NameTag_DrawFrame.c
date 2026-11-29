// decomp: module=unk_autoload_0 addr=0x02327dac name=NameTag_DrawFrame
#include "include/sprite_anim.h"

#pragma thumb on
#pragma optimize_for_size on

#define NAME_TAG_BUTTON 0xf

typedef struct {
    u8 unk_0[0xc];
    u16 nameWidth;      /* 0x0c */
    u8 unk_e[8];
    u16 unk_16;
} NameTagLayout;

extern NameTagLayout G_023a060c;
typedef struct {
    u32 frame[3];
} NameTagFrames;

extern const NameTagFrames G_0233a0fc;
extern u8 G_0235ed70[];
extern SpriteAnim G_0233b5cc;

OamBuffer *Oam_GetSubBuffer(void);
void FUN_023210c8(void *layout, int a, int b, int c, int d);
int NameTag_GetExtraWidth(int width, int scale);
int ButtonPanel_GetButtonFrame(int button, BOOL selected);
void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette);

void NameTag_DrawFrame(void)
{
    NameTagFrames frames;
    int i;
    OamBuffer *buffer;
    int x;

    frames = G_0233a0fc;
    G_023a060c.unk_16 = 6;
    FUN_023210c8(&G_023a060c, 0, 0, 0, 0);
    for (i = 0; i < sizeof(frames.frame) / sizeof(frames.frame[0]); i++) {
        buffer = Oam_GetSubBuffer();
        x = NameTag_GetExtraWidth(G_023a060c.nameWidth, i);
        OamBuffer_AddSpriteAtWithPalette(buffer, G_0235ed70, &G_0233b5cc, frames.frame[i], x, 0,
                                         ButtonPanel_GetButtonFrame(NAME_TAG_BUTTON, TRUE));
    }
}
