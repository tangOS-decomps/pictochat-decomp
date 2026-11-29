#include "include/nds/types.h"

#define reg_MI_MCCNT1 (*(volatile u32 *)0x040001a4)
#define reg_MI_MCD1 (*(volatile u32 *)0x04100010)

#define REG_MI_MCCNT1_START_MASK 0x80000000
#define REG_MI_MCCNT1_RDY_MASK 0x00800000

#define CARD_ROM_PAGE_SIZE 512

typedef struct CARDiRomStatics {
    u32 unk_00;
    u32 unk_04;
    u32 cachePage;      // ROM offset of the page held in cacheBuf
} CARDiRomStatics;

extern CARDiRomStatics G_023c10c4;
extern u32 G_023c1100[CARD_ROM_PAGE_SIZE / sizeof(u32)];

void CARDi_StartReadPage(u32 offset);
void FUN_02337584(const void *src, void *dst, u32 size);

// The CARD library was built with loop rotation off.
#pragma opt_rotateloops off

// Reads card ROM a page at a time by polling the data register, going through
// a one-page cache whenever the request is not page-aligned on both ends.
// decomp: module=unk_autoload_0 addr=0x02332598 name=CARDi_ReadRomWithCPU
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
            FUN_02337584((u8 *)G_023c1100 + mod, buffer, len);
        }
        buffer = (u8 *)buffer + len;
        length -= len;
        offset += len;
    }
    G_023c10c4.cachePage = cachePage;
    return result;
}
