// decomp: module=arm7 addr=0x022d8138 name=WlMem_CopyMacPair
#pragma arm on
extern "C" {
    void WlMem_CopyMacPair(unsigned short *dst, unsigned short *srcA, unsigned short *srcB) {
        dst[0] = srcA[0]; dst[1] = srcA[1]; dst[2] = srcA[2];
        dst[3] = srcB[0]; dst[4] = srcB[1]; dst[5] = srcB[2];
    }
}
