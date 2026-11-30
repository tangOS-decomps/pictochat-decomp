// decomp: module=unk_autoload_0 addr=0x0233946c name=PMi_SaveAndStopDma
// Before sleep: remember each DMA channel's control word, then let every
// channel finish (or stop the repeating ones) so nothing runs while asleep.

#include "include/pm.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

#define REG_DMA0CNT_ADDR        0x040000b8
#define REG_CARDCNT             (*(volatile u32 *)0x040001a4)
#define CARD_CNT_BUSY           0x80000000
#define MI_DMA_MAX_NUM          3
#define MI_DMA_TIMING_MASK      0x38000000
#define MI_DMA_TIMING_H_BLANK   0x18000000
#define MI_DMA_TIMING_DISP      0x20000000
#define MI_DMA_TIMING_CARD      0x28000000
#define MI_DMA_CONTINUOUS_ON    0x02000000

void PMi_SaveAndStopDma(void)
{
    u32 *saved = G_023c3564.dmaCnt;
    u32 i;

    for (i = 0; i <= MI_DMA_MAX_NUM; i++) {
        volatile u32 *cnt = (volatile u32 *)(REG_DMA0CNT_ADDR + i * 12);

        saved[i] = *cnt;

        switch (*cnt & MI_DMA_TIMING_MASK) {
        case MI_DMA_TIMING_CARD:
            while (REG_CARDCNT & CARD_CNT_BUSY) {
            }
            break;
        case MI_DMA_TIMING_H_BLANK:
        case MI_DMA_TIMING_DISP:
            MI_WaitDma(i);
            break;
        default:
            if ((*cnt & MI_DMA_CONTINUOUS_ON) == 0) {
                MI_WaitDma(i);
            } else {
                MI_StopDma(i);
            }
            break;
        }
    }
}
