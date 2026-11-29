// decomp: module=arm7 addr=0x022d8c1c name=WlHw_ReadRxBuf
// flags: -O4,s -noThumb
//
// Copies a halfword-rounded block out of the MAC RX ring in W RAM, wrapping
// at 0x04805f60 back by the ring size kept at work+0x3de.

typedef struct WlWork {
    unsigned char pad0[0x3de];
    unsigned short rxBufSize;       /* +0x3de */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define W_RXBUF_END 0x04805f60

extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);

void WlHw_ReadRxBuf(void *dst, unsigned int src, unsigned int length)
{
    unsigned int first;
    unsigned int rest;

    length = (length + 1) & ~1;
    if (src + length > W_RXBUF_END) {
        first = W_RXBUF_END - src;
        rest = length - first;
    } else {
        first = length;
        rest = 0;
    }
    FUN_037cb78c((const void *)src, dst, first);
    if (rest != 0) {
        FUN_037cb78c((const void *)(src + first - WL_WORK->rxBufSize), (unsigned char *)dst + first, rest);
    }
}
