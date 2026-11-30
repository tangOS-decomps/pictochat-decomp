// decomp: module=arm7 addr=0x022d8cfc name=WlRx_CopyWepFrame
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Same shape as WlRx_CopyFrame but the payload starts at +0x28 instead of +0x24:
// copies the 0x24-byte header to `hdr`, then the halfword-rounded payload to
// `body` when `len` is non-zero.

void WlRx_CopyWepFrame(const unsigned char *src, void *hdr, void *body, int len)
{
    FUN_037cb78c(hdr, src, 0x24);
    if (len != 0) {
        FUN_037cb78c(body, src + 0x28, (len + 1) & ~1);
    }
}
