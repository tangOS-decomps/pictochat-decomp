// flags: -O4,p
#include "include/nds/types.h"
#include "include/nitro/card/card.h"
#include "include/card_common.h"
#include "include/nitro/mi/memory.h"

#define reg_MI_MCCNT0 (*(volatile u16 *)0x040001a0)
#define reg_MI_MCCMD0 (*(volatile u32 *)0x040001a8)
#define reg_MI_MCCMD1 (*(volatile u32 *)0x040001ac)
#define reg_MI_MCCNT1 (*(volatile u32 *)0x040001a4)

#define REG_MI_MCCNT0_SEL_MASK 0x2000
#define REG_MI_MCCNT0_E_MASK 0x8000
#define REG_MI_MCCNT0_I_MASK 0x4000
#define REG_MI_MCCNT1_START_MASK 0x80000000

#define MI_HToBE32(v) ((((v) & 0xff000000) >> 24) | (((v) & 0x00ff0000) >> 8) | (((v) & 0x0000ff00) << 8) | ((v) << 24))

// Puts an 8-byte card ROM command (command byte + 32-bit offset) on the bus.
void CARDi_SetRomOp(u32 command, u32 offset)
{
    u32 cmd1 = (offset >> 8) | (command << 24);
    u32 cmd2 = offset << 24;

    while ((reg_MI_MCCNT1 & REG_MI_MCCNT1_START_MASK) != 0) {
    }
    reg_MI_MCCNT0 = (u16)((reg_MI_MCCNT0 & ~REG_MI_MCCNT0_SEL_MASK) | (REG_MI_MCCNT0_E_MASK | REG_MI_MCCNT0_I_MASK));
    reg_MI_MCCMD0 = MI_HToBE32(cmd1);
    reg_MI_MCCMD1 = MI_HToBE32(cmd2);
}

#define CARD_ROMCMD_READ_PAGE 0xb7
#define CARD_ROM_CTRL_PAGE_SIZE_MASK 0x07000000
#define CARD_ROM_CTRL_START_PAGE1 0xa1000000    // start, 1 page (512 bytes), reset released

// Bus timing for normal reads, from the card's ROM header copy.
extern u32 G_02fffae0;

// Starts reading one 512-byte page of card ROM at offset.
void CARDi_StartReadPage(u32 offset)
{
    CARDi_SetRomOp(CARD_ROMCMD_READ_PAGE, offset);
    reg_MI_MCCNT1 = (G_02fffae0 & ~CARD_ROM_CTRL_PAGE_SIZE_MASK) | CARD_ROM_CTRL_START_PAGE1;
}

#pragma push
#define reg_MI_MCD1 (*(volatile u32 *)0x04100010)

#define REG_MI_MCCNT1_RDY_MASK 0x00800000

// The CARD library was built with loop rotation off.
#pragma opt_rotateloops off

// Reads card ROM a page at a time by polling the data register, going through
// a one-page cache whenever the request is not page-aligned on both ends.
int CARDi_ReadRomWithCPU(void *userdata, void *buffer, u32 offset, u32 length)
{
    int result = (int)length;
    u32 cachePage = G_023c10c4.cachePage;
    u32 page;

    while (length > 0) {
        u32 *dst = (u32 *)buffer;
        u32 len = CARD_ROM_PAGE_SIZE;

        page = offset & ~(CARD_ROM_PAGE_SIZE - 1);

        if (page == cachePage) {
            dst = G_023c1100;
        } else {
            if (page != offset || ((u32)dst & 3) != 0 || length < len) {
                dst = G_023c1100;
                cachePage = page;
            }
            CARDi_StartReadPage(page);
            {
                u32 word = 0;
                for (;;) {
                    u32 ctrl = reg_MI_MCCNT1;
                    if (ctrl & REG_MI_MCCNT1_RDY_MASK) {
                        u32 data = reg_MI_MCD1;
                        if (word < CARD_ROM_PAGE_SIZE / sizeof(u32))
                            dst[word++] = data;
                    }
                    if (!(ctrl & REG_MI_MCCNT1_START_MASK))
                        break;
                }
            }
        }
        if (dst == G_023c1100) {
            u32 mod = offset - page;
            len = CARD_ROM_PAGE_SIZE - mod;
            if (length <= len)
                len = length;
            MI_CpuCopy8((u8 *)G_023c1100 + mod, buffer, len);
        }
        buffer = (u8 *)buffer + len;
        length -= len;
        offset += len;
    }
    G_023c10c4.cachePage = cachePage;
    return result;
}
#pragma pop

// Card ROM reads start out done by the CPU.
void CARDi_InitRomReadFunc(void)
{
    G_023c10c4.readFunc = CARDi_ReadRomWithCPU;
}
