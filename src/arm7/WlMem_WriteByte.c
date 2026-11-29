// decomp: module=arm7 addr=0x022d8d40 name=WlMem_WriteByte
// flags: -O4,s -noThumb

void WlMem_WriteByte(unsigned short *dst, unsigned short value)
{
    if ((unsigned int)dst & 1) {
        *(unsigned short *)((char *)dst - 1) =
            (*(unsigned short *)((char *)dst - 1) & 0xff) | (value << 8);
    } else {
        *dst = (*dst & 0xff00) | (value & 0xff);
    }
}
