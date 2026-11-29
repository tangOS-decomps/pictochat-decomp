// decomp: module=unk_autoload_0 addr=0x023257b4 name=DrawCanvas_OverlayPixels
#include "include/draw_canvas.h"
#include "include/nitro/os/cache.h"

#pragma thumb on
#pragma optimize_for_size on

/* Copies the non-zero 4bpp pixels of src over dest, leaving dest where src is transparent. */
void DrawCanvas_OverlayPixels(u8 *dest, const u8 *src, int size)
{
    int i;
    u8 *out;
    int low;
    int high;

    out = dest;
    for (i = 0; i < size; i++) {
        low = *src & 0x0F;
        if ((u8)low) {
            *out = (*out & 0xF0) + low;
        }
        high = *src & 0xF0;
        if ((u8)high) {
            *out = high + (*out & 0x0F);
        }
        out++;
        src++;
    }
    DC_FlushRange(dest, size);
}
