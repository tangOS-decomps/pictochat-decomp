// decomp: module=arm7 addr=0x022d87fc name=WlHw_InitFromFirmware
// flags: -O4,s -noThumb
//
// Wireless init from the firmware header: 16 W registers from firmware 0x44
// (offsets in G_02316418), then the RF chip entries from 0xce. Type 3 chips
// take one byte per entry plus an index; the others take (bits + 7) / 8 bytes
// per entry, and type 2 keeps the entry whose top bits are 9.

typedef struct WlFwRfInfo {
    unsigned short rfType;          /* +0x0 fw 0x40 */
    unsigned short rfBits;          /* +0x2 fw 0x41 */
    unsigned short rfCount;         /* +0x4 fw 0x42 */
    unsigned short unk_6;           /* +0x6 fw 0x43 */
    unsigned short rfExtra;         /* +0x8 */
    unsigned short pad_a;
    unsigned int rfSaved;           /* +0xc */
} WlFwRfInfo;

typedef struct WlWork {
    unsigned char pad0[0x5f8];
    WlFwRfInfo rf;                  /* +0x5f8 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define REG_W_RF_CNT (*(volatile unsigned short *)0x04808184)
#define W_REG(offset) (*(volatile unsigned short *)(0x04808000 + (offset)))

extern const unsigned short G_02316418[16];
extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);
extern void WlHw_WriteRf(unsigned int value);

void WlHw_InitFromFirmware(void)
{
    unsigned int i;
    int offset;
    unsigned int count;
    int bytes;
    WlFwRfInfo *rf = &WL_WORK->rf;
    unsigned int data;
    unsigned int value = 0;

    for (i = 0; i < 16; i++) {
        WlWork_ReadFirmwareData(0x44 + i * 2, 2, &value);
        W_REG(G_02316418[i]) = value;
    }

    data = ((unsigned int)rf->rfBits >> 7) << 8;
    data = (rf->rfBits & 0x7f) | data;
    REG_W_RF_CNT = data;
    offset = 0xce;
    bytes = ((rf->rfBits & 0x7f) + 7) / 8;
    count = rf->rfCount;

    if (rf->rfType == 3) {
        WlWork_ReadFirmwareData(0xce + count, 1, &rf->rfExtra);
        for (i = 0; i < count; i++, offset++) {
            data = 0;
            WlWork_ReadFirmwareData(offset, 1, &data);
            data |= (i << 8) + 0x50000;
            WlHw_WriteRf(data);
        }
    } else {
        data = 0;
        while (count != 0) {
            WlWork_ReadFirmwareData(offset, bytes, &data);
            WlHw_WriteRf(data);
            count--;
            offset += bytes;
            if (rf->rfType == 2 && (data >> 18) == 9) {
                rf->rfSaved = data & ~0x7c00;
            }
        }
    }
}
