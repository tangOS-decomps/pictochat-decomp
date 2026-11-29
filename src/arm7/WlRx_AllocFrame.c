// decomp: module=arm7 addr=0x022c36f8 name=WlRx_AllocFrame
// flags: -O4,s -noThumb

// Copies one received frame (12-byte RX header plus body) out of MAC RAM into
// a new block from the RX buffer list, records the body length, and packs
// the RSSI byte into the high byte of the rate halfword. Returns the block's
// payload pointer, or 0 when no block is free.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlRxBlock {
    unsigned char hdr[0x10];
    unsigned char pad[6];
    u16 length;             /* +0x16 */
    unsigned char pad1[6];
    u16 rate;               /* +0x1e */
    unsigned char pad2[2];
    u16 rssi;               /* +0x22 */
} WlRxBlock;

typedef struct WlWork {
    unsigned char pad[0x188];
    unsigned char rxList[1];    /* +0x188 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern WlRxBlock *BufList_Alloc(int owner, unsigned int size);
extern void FUN_00dd443c(void *dst, const void *src, u32 len);

void *WlRx_AllocFrame(const void *src, u32 len)
{
    WlRxBlock *blk = BufList_Alloc((int)WL_WORK->rxList, len + 0x22);
    u8 hi;
    u8 lo;
    if (blk == 0)
        return 0;
    FUN_00dd443c((u8 *)blk + 0x18, src, len + 0xc);
    blk->length = len - 0x18;
    hi = (u8)blk->rssi;
    lo = (u8)blk->rate;
    blk->rate = lo | ((u32)(hi << 16) >> 8);
    return blk->hdr + 0x10;
}
