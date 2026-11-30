// decomp: module=unk_autoload_0 addr=0x02325b74 name=DrawCanvas_FindUsedBands
#include "include/draw_canvas.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on
#pragma optimize_for_size on

#define CANVAS_BAND_COUNT 5
#define CANVAS_BAND_SIZE 0x800      /* two rows of 32 tiles: 16 pixel lines */
#define CANVAS_TILE_ROW_SIZE 0x400

/*
 * Finds the bands of a 256x80 drawing that hold any pixels, so only those are sent.
 * Returns the first used band and stores how many follow in *bandCount, or NULL
 * when the drawing is empty. With skipNameTag the tiles under the name tag are
 * cleared first, and a band kept only for them is put back.
 */
u8 *DrawCanvas_FindUsedBands(u8 *pixels, int *bandCount, BOOL skipNameTag)
{
    int nameTagSize = ((NameTag_GetWidth() & ~7) + DRAW_AREA_LEFT) / 8 * 32;

    if (skipNameTag) {
        MIi_CpuClearFast(0, pixels, nameTagSize);
        MIi_CpuClearFast(0, pixels + CANVAS_TILE_ROW_SIZE, nameTagSize);
    }

    *bandCount = CANVAS_BAND_COUNT;
    while (DrawCanvas_IsBlank((u32 *)pixels, CANVAS_BAND_SIZE) && *bandCount != 0) {
        pixels += CANVAS_BAND_SIZE;
        (*bandCount)--;
    }
    if (*bandCount == 0) {
        return NULL;
    }

    if (*bandCount >= 1) {
        while (DrawCanvas_IsBlank((u32 *)(pixels + (*bandCount - 1) * CANVAS_BAND_SIZE), CANVAS_BAND_SIZE)) {
            (*bandCount)--;
        }
        if (skipNameTag) {
            if (!DrawCanvas_IsBlank((u32 *)pixels, nameTagSize) || !DrawCanvas_IsBlank((u32 *)(pixels + CANVAS_TILE_ROW_SIZE), nameTagSize)) {
                (*bandCount)++;
                pixels -= CANVAS_BAND_SIZE;
            }
        }
    }
    return pixels;
}
