// flags: -noThumb
#pragma arm on
    void WlMem_CopyMac(unsigned short *dst, unsigned short *src) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
