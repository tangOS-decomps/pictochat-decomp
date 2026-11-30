#ifndef SPRITE_ANIM_H
#define SPRITE_ANIM_H

#include "include/oam_buffer.h"
#include "include/font.h"

/* A frame is placed with the same anchor word the text code uses: x.pos/y.pos is
   measured from the point given by x.anchor/y.anchor on the frame's size. */
typedef struct {
    FontAlign x;
    FontAlign y;
    u32 frame;
} SpriteAnimFrame;

typedef struct {
    u16 width : 8;
    u16 height : 8;
} SpriteFrameSize;

typedef struct {
    u8 header[8];
    SpriteAnimFrame frames[1];
} SpriteAnim;

/* One OAM entry of a frame, plus the character index relative to the sprite's char data. */
typedef struct {
    OamEntry oam;
    u16 charNo;
    u16 pad;
} SpriteCell;

/* Sub screen sprite character data and its main animation table. */
extern u8 G_0235ed70[];
extern SpriteAnim G_0233b5cc;

BOOL OamBuffer_AddSprite(void *sprite, SpriteAnim *anim, OamBuffer *buf, int frameNo, int x, int y,
                         int palette, int objMode, int priority);

void OamBuffer_AddSpriteWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int palette);
void OamBuffer_AddSpriteWithObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int objMode);
void OamBuffer_AddSpriteWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo,
                                               int palette, int priority);
void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y);
void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y,
                                      int palette);
void OamBuffer_AddSpriteAtWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x,
                                                 int y, int palette, int priority);

#endif
