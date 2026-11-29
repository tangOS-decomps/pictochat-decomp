// decomp: module=arm7 addr=0x022d8c1c name=WlHw_ReadRxBuf
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Copies a halfword-rounded block out of the MAC RX ring in W RAM, wrapping
// at 0x04805f60 back by the ring size kept at work+0x3de.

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
        FUN_037cb78c((const void *)(src + first - WL_WORK->mac.rxBufLen), (unsigned char *)dst + first, rest);
    }
}
