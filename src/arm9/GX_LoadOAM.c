// decomp: module=unk_autoload_0 addr=0x023368c0 name=GX_LoadOAM
// Copies `size` bytes from `src` to `offset` within the main OAM (0x07000000): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

extern void MIi_DmaCopy32(int, int, int, unsigned int, int);
extern void MIi_CpuCopy32(int, int, unsigned int);
extern int G_0236a17c[];

void GX_LoadOAM(int src, int offset, unsigned int size)
{
    if (G_0236a17c[0] != -1 && size > 0x30) {
        MIi_DmaCopy32(G_0236a17c[0], src, offset + 0x07000000, size, 1);
        return;
    }
    MIi_CpuCopy32(src, offset + 0x07000000, size);
}
