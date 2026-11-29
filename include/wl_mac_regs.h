// DS wireless MAC registers (0x04808000 block) as the ARM7 driver uses them.
// Names follow the public GBATEK register list.
#ifndef WL_MAC_REGS_H
#define WL_MAC_REGS_H

#define WL_MAC_REG(off)         (*(volatile unsigned short *)(0x04808000 + (off)))

#define W_MODE_RST              WL_MAC_REG(0x004)
#define W_MODE_WEP              WL_MAC_REG(0x006)
#define W_TXSTATCNT             WL_MAC_REG(0x008)
#define W_X_00A                 WL_MAC_REG(0x00a)
#define W_IF                    WL_MAC_REG(0x010)
#define W_IE                    WL_MAC_REG(0x012)
#define W_AID_LOW               WL_MAC_REG(0x028)
#define W_AID_FULL              WL_MAC_REG(0x02a)
#define W_RXCNT                 WL_MAC_REG(0x030)
#define W_WEP_CNT               WL_MAC_REG(0x032)
#define W_POWER_TX              WL_MAC_REG(0x038)
#define W_RANDOM                WL_MAC_REG(0x044)
#define W_POWER_048             WL_MAC_REG(0x048)
#define W_TXREQ_RESET           WL_MAC_REG(0x0ac)
#define W_TXREQ_SET             WL_MAC_REG(0x0ae)
#define W_TXBUF_RESET           WL_MAC_REG(0x0b4)
#define W_RXFILTER              WL_MAC_REG(0x0d0)
#define W_RXFILTER2             WL_MAC_REG(0x0e0)
#define W_US_COUNTCNT           WL_MAC_REG(0x0e8)
#define W_US_COMPARECNT         WL_MAC_REG(0x0ea)
#define W_US_COMPARE0           WL_MAC_REG(0x0f0)
#define W_US_COMPARE1           WL_MAC_REG(0x0f2)
#define W_US_COMPARE2           WL_MAC_REG(0x0f4)
#define W_US_COMPARE3           WL_MAC_REG(0x0f6)
#define W_US_COUNT0             WL_MAC_REG(0x0f8)
#define W_US_COUNT1             WL_MAC_REG(0x0fa)
#define W_US_COUNT2             WL_MAC_REG(0x0fc)
#define W_US_COUNT3             WL_MAC_REG(0x0fe)
#define W_POST_BEACON           WL_MAC_REG(0x134)
#define W_RXSTAT_INC_IE         WL_MAC_REG(0x1aa)
#define W_RXSTAT_OVF_IE         WL_MAC_REG(0x1ae)

#endif
