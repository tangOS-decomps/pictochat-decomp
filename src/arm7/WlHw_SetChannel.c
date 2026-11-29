// decomp: module=arm7 addr=0x022d793c name=WlHw_SetChannel
// flags: -O4,s -noThumb

// Tunes the radio to a channel the enable mask allows (error 5 otherwise).
// The RF chip type picks the register set: types 2 and 5 take two 3-byte RF
// words per channel from firmware 0xf2, type 3 walks per-channel BB and RF
// tables 15 bytes apart. Power is forced on around the writes.
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlFwRfInfo {
    u16 rfType;                     /* +0x0 fw 0x40 */
    u16 rfBits;                     /* +0x2 fw 0x41 */
    u16 rfCount;                    /* +0x4 fw 0x42 */
    u16 bbCount;                    /* +0x6 fw 0x43 */
    u16 rfExtra;                    /* +0x8 */
    u16 pad_a;
    u32 rfSaved;                    /* +0xc */
} WlFwRfInfo;

typedef struct WlWork {
    unsigned char pad000[0x32c];
    u16 enableChannel;              /* +0x32c */
    unsigned char pad32e[0x3be - 0x32e];
    u16 channel;                    /* +0x3be */
    unsigned char pad3c0[0x5f8 - 0x3c0];
    WlFwRfInfo rf;                  /* +0x5f8 */
} WlWork;

/* Two firmware readers outside this module: a cached copy and the flash itself. */
typedef void (*WlFirmwareReadFunc)(u32 offset, u32 length, void *dst);

#define WL_WORK (*(WlWork **)0x0380fff4)
#define REG_W_POWERSTATE (*(volatile u16 *)0x0480803c)
#define REG_W_POWERFORCE (*(volatile u16 *)0x04808040)
#define REG_W_POWER_UNK  (*(volatile u16 *)0x04808048)
#define REG_W_RF_STATUS  (*(volatile u16 *)0x04808214)

extern void WlHw_WriteBb(u32 cmd, u32 data);
extern void WlHw_WriteRf(u32 value);

u16 WlHw_SetChannel(u16 channel, int fromCache)
{
    WlFirmwareReadFunc read;
    u16 saved;
    u32 index;
    u32 base;
    u32 value;
    u32 reg;
    u32 offset;
    u32 i;

    if (fromCache) {
        read = (WlFirmwareReadFunc)0x0231615c;
    } else {
        read = (WlFirmwareReadFunc)0x023160fc;
    }
    if (!(WL_WORK->enableChannel & (1 << channel))) {
        return 5;
    }

    saved = REG_W_POWERFORCE;
    REG_W_POWERFORCE = 0x8001;
    {
        int state;
        u16 rfStatus;
        do {
            state = REG_W_POWERSTATE >> 8;
            rfStatus = REG_W_RF_STATUS;
        } while (state != 2 || (rfStatus != 0 && rfStatus != 9));
    }

    WL_WORK->channel = channel;
    switch (WL_WORK->rf.rfType) {
    case 2:
    case 5:
        index = channel - 1;
        base = index * 6;
        value = 0;
        read(base + 0xf2, 3, &value);
        WlHw_WriteRf(value);
        read(base + 0xf5, 3, &value);
        WlHw_WriteRf(value);
        value = 0;
        if (WL_WORK->rf.rfSaved & 0x10000) {
            if (!(WL_WORK->rf.rfSaved & 0x8000)) {
                read(index + 0x154, 1, &value);
                value = WL_WORK->rf.rfSaved | ((value & 0x1f) << 10);
                WlHw_WriteRf(value);
            }
        } else {
            read(index + 0x146, 1, &value);
            WlHw_WriteBb(0x1e, value);
        }
        break;
    case 3:
        offset = WL_WORK->rf.rfCount + 0xcf;
        for (i = 0; i < WL_WORK->rf.rfExtra; i++) {
            value = 0;
            reg = 0;
            read(offset, 1, &reg);
            read(offset + channel, 1, &value);
            WlHw_WriteBb(reg, value);
            offset += 15;
        }
        for (i = 0; i < WL_WORK->rf.bbCount; i++) {
            value = 0;
            read(offset, 1, &value);
            value <<= 8;
            read(offset + channel, 1, &value);
            value |= 0x50000;
            WlHw_WriteRf(value);
            offset += 15;
        }
        break;
    }

    REG_W_POWERFORCE = saved;
    REG_W_POWER_UNK = 3;
    return 0;
}
