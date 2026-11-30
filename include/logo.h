#ifndef LOGO_H
#define LOGO_H

// Decoding of the Nintendo logo stored in the ROM header copy (0x9c bytes at
// header + 0xc0). The BIOS does it in three passes: Huffman with a fixed tree,
// 16-bit difference unfilter, then 1bpp to 4bpp bit unpacking.

#include "include/nds/types.h"
#include "include/nitro/mi/uncompress.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOGO_DATA_SIZE 0x9c

extern MIUnpackBitsParam G_02369d10;
#define logoUnpackParam G_02369d10

extern const u8 G_0233a11c[0x24];       // Huffman header and tree of the logo stream
#define logoHuffmanHeader G_0233a11c
extern const MIReadStreamCallbacks G_0233a108;
#define logoStreamCallbacks G_0233a108

void Logo_UnfilterDiff16(const void *srcp, void *destp);
void FUN_0232da34(const void *logo, void *dst, void *work);   // Logo_Unpack once matched (parked)
void Logo_Decode(const void *logo, void *dst, u32 color, void *buffer);

#ifdef __cplusplus
}
#endif

#endif // LOGO_H
