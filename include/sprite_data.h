#ifndef SPRITE_DATA_H
#define SPRITE_DATA_H

// Sprite cell banks and character data blocks as stored in the archive. Both
// locate their tables with offsets counted from the start of the block.

#include "include/sprite_anim.h"

#ifdef __cplusplus
extern "C" {
#endif

// One frame of a cell bank: its size and the run of cells that draw it.
typedef struct SpriteFrame {
    SpriteFrameSize size;   // 0x0
    u16 firstCell;          // 0x2
    u16 cellCount;          // 0x4
} SpriteFrame;

typedef struct SpriteData {
    u8 unk_00[8];
    u32 frameOffset;        // 0x08: SpriteFrame table
    u32 cellOffset;         // 0x0c: SpriteCell table
} SpriteData;

typedef struct CharData {
    u8 unk_00[0x10];
    u32 pixelOffset;        // 0x10
    u32 pixelSize;          // 0x14: bytes
} CharData;

SpriteFrame *SpriteData_GetFrame(SpriteData *sprite, int frame);
u16 SpriteData_GetCellCount(SpriteData *sprite, int frame);
SpriteCell *SpriteData_GetCells(SpriteData *sprite, int frame);
void *CharData_GetPixels(CharData *charData);
u32 CharData_GetSize(CharData *charData);

#ifdef __cplusplus
}
#endif

#endif // SPRITE_DATA_H
