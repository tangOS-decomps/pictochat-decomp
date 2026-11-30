// decomp: module=arm7 addr=0x022c3a88 name=WlRx_InitBuffer
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nitro/mi/memory.h"

#define WL_REG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WL_RAM(off) (*(volatile unsigned short *)(0x04804000 + (off)))

// Lays out the RX ring in MAC RAM after a TX area whose size depends on the
// configured mode, and programs the W_RXBUF_* registers to match.
void WlRx_InitBuffer(void)
{
    WlWork *work = WL_WORK;
    WlMacState *mac = &work->mac;
    WlRxState *rx = &work->rx;
    unsigned int txSize;
    unsigned short rxStart;

    MIi_CpuClear32(0, rx, sizeof(WlRxState));
    WL_REG(0x30) = 0x8000;

    switch (WL_WORK->mac.mode) {
    case 0:
        txSize = 0x794;
        break;
    case 1:
        txSize = 0x10c4;
        break;
    case 2:
        txSize = 0xbfc;
        break;
    case 3:
        txSize = 0x794;
        break;
    }

    WL_REG(0x50) = 0x04804000 + txSize;
    rxStart = txSize >> 1;
    WL_REG(0x56) = rxStart;
    WL_REG(0x52) = 0x5f60;
    WL_REG(0x5a) = rxStart;
    rx->readEnd = rxStart;
    rx->unk_00 = 0xffff;
    mac->rxBufLen = 0x5f60 - 0x4000 - txSize;
    WL_REG(0x62) = 0x5f5e;
    WL_REG(0x30) = 0x8001;
    WL_REG(0x24c) = 0xffff;
    WL_REG(0x24e) = 0xffff;
    WL_RAM(0x1f70) = 0xffff;
    WL_RAM(0x1f72) = 0xffff;
    WL_RAM(0x1f7e) = 0xffff;
    WL_RAM(0x1f76) = 0xffff;
}
