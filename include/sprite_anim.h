#ifndef SPRITE_ANIM_H
#define SPRITE_ANIM_H

#include "include/oam_buffer.h"

/* Where a frame's offset is measured from, relative to the frame's size. */
typedef struct {
    s16 offset : 12;
    u16 align : 2;
    u16 : 2;
} SpriteAnchor;

typedef struct {
    SpriteAnchor x;
    SpriteAnchor y;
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

BOOL OamBuffer_AddSprite(void *sprite, SpriteAnim *anim, OamBuffer *buf, int frameNo, int x, int y,
                         int palette, int objMode, int priority);

#endif
