//cpp
// decomp: module=unk_autoload_0 addr=0x02336840 name=GX_LoadOBJPltt

// Copies `size` bytes from `src` to `offset` within the main OBJ palette (0x05000200): by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern "C" {
extern void MIi_DmaCopy16(int, int, int, unsigned int, int);
extern void MIi_CpuCopy16(int, int, unsigned int);
extern int G_0236a17c[];
void GX_LoadOBJPltt(int src, int offset, unsigned int size)
{
    if (G_0236a17c[0] != -1 && size > 0x1c) {
        MIi_DmaCopy16(G_0236a17c[0], src, offset + 0x5000200, size, 1);
        return;
    }
    MIi_CpuCopy16(src, offset + 0x5000200, size);
}
}
