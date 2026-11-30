// decomp: module=arm7 addr=0x022d8cb8 name=WlRx_CopyFrame
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Splits a packed 0x24-byte header + trailing payload out of `src`: the header
// is copied to `hdr`, and when `len` is non-zero the payload following it is
// copied to `body` rounded up to a halfword count.

void WlRx_CopyFrame(const unsigned char *src, void *hdr, void *body, int len)
{
    FUN_037cb78c(hdr, src, 0x24);
    if (len != 0) {
        FUN_037cb78c(body, src + 0x24, (len + 1) & ~1);
    }
}
