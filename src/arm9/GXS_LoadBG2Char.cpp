//cpp
// decomp: module=unk_autoload_0 addr=0x02336ce8 name=GXS_LoadBG2Char

// Copies `size` bytes from `src` to `offset` within the sub BG2 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern "C" {
extern void *G2S_GetBG2CharPtr(void);
extern void MIi_DmaCopy32(int, int, int, unsigned int, int);
extern void MIi_CpuCopy32(int, int, unsigned int);
extern int G_0236a17c[];

void GXS_LoadBG2Char(int src, int offset, unsigned int size)
{
    void *p = G2S_GetBG2CharPtr();
    if (G_0236a17c[0] != -1 && size > 0x30) {
        MIi_DmaCopy32(G_0236a17c[0], src, (int)p + offset, size, 1);
        return;
    }
    MIi_CpuCopy32(src, (int)p + offset, size);
}
}
