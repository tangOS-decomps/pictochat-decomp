// decomp: module=arm7 addr=0x022c9c18 name=SND_CommandInit
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/snd/snd.h"

typedef unsigned int u32;

void FUN_022c7c8c(void*, void*, u32);
extern unsigned char G_038069bc[];
extern unsigned char G_038069dc[];
extern unsigned char G_03801b39[];
extern volatile u32 G_03805838;

void SND_CommandInit(void)
{
    FUN_022c7c8c(G_038069bc, G_038069dc, 8);
    PXI_SetFifoRecvCallback(7, G_03801b39);
    G_03805838 = 0;
}
