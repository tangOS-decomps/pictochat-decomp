#ifndef LOGO_H
#define LOGO_H

// Decoding of the Nintendo logo stored in the ROM header copy (0x9c bytes at
// header + 0xc0). The BIOS does it in three passes: Huffman with a fixed tree,
// 16-bit difference unfilter, then 1bpp to 4bpp bit unpacking.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOGO_DATA_SIZE 0x9c

// BIOS read-stream callbacks for the *FromDevice decompressors.
typedef struct MIReadStreamCallbacks {
    int (*initStream)(const u8 *devicep, void *ramp, const void *paramp);
    int (*terminateStream)(const u8 *devicep);
    u8 (*readByte)(const u8 *devicep);
    u16 (*readShort)(const u8 *devicep);
    u32 (*readWord)(const u8 *devicep);
} MIReadStreamCallbacks;

typedef struct MIUnpackBitsParam {
    u16 srcNum;
    u8 srcBitNum;
    u8 destBitNum;
    u32 destOffset : 31;
    u32 destOffset0_on : 1;
} MIUnpackBitsParam;

extern MIUnpackBitsParam G_02369d10;
#define logoUnpackParam G_02369d10

extern const u8 G_0233a11c[0x24];       // Huffman header and tree of the logo stream
#define logoHuffmanHeader G_0233a11c
extern const MIReadStreamCallbacks G_0233a108;
#define logoStreamCallbacks G_0233a108

void SVC_UnpackBits(const void *srcp, void *destp, const MIUnpackBitsParam *paramp);   // swi 0x10, BitUnPack
void SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp, const MIReadStreamCallbacks *callbacks);  // swi 0x13, Huffman from device
void MIi_CpuCopy16(const void *src, void *dst, u32 size);    // 16-bit CPU copy
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);    // 32-byte block copy

void Logo_UnfilterDiff16(const void *srcp, void *destp);
void FUN_0232da34(const void *logo, void *dst, void *work);   // Logo_Unpack once matched (parked)
void Logo_Decode(const void *logo, void *dst, u32 color, void *buffer);

#ifdef __cplusplus
}
#endif

#endif // LOGO_H
