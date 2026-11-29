// decomp: module=arm7 addr=0x022d811c name=WlMem_CopyMac
#pragma arm on
extern "C" {
    void WlMem_CopyMac(unsigned short *dst, unsigned short *src) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
}
