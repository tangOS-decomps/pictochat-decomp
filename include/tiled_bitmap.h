#ifndef TILED_BITMAP_H
#define TILED_BITMAP_H

#include "include/game_common.h"

/* A 4bpp bitmap stored as 8x8 character tiles, row-major by tile. */
typedef struct TiledBitmap {
    u16 *pixels;
    u16 width;
    u16 height;
} TiledBitmap;

#endif
