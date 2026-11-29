// decomp: module=arm7 addr=0x022d93e0 name=WlHw_TestWRam
// flags: -O4,s -noThumb

// Self test of the 8 KB wireless RAM: writes a falling count, then 0x5a5a and
// 0xa5a5 alternating with their complements, reading each pass back. After
// more than 0x20 bad halfwords it stops early; any error sets bit 1 of the
// error flags.

typedef struct WlWork {
    unsigned char pad0[0x33e];
    unsigned short errorFlags;      /* +0x33e */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define W_RAM ((volatile unsigned short *)0x04804000)
#define W_RAM_SIZE 0x2000

void WlHw_TestWRam(void)
{
    unsigned int errors = 0;
    volatile unsigned short *p;
    unsigned int i;
    unsigned short value;

    p = W_RAM;
    value = 0xffff;
    for (i = 0; i < W_RAM_SIZE; i += 2) {
        *p++ = value--;
    }
    p = W_RAM;
    value = 0xffff;
    for (i = 0; i < W_RAM_SIZE; i += 2, p++, value--) {
        if (*p != value) {
            if (errors++ > 0x20) {
                goto done;
            }
        }
    }

    p = W_RAM;
    value = 0x5a5a;
    for (i = 0; i < W_RAM_SIZE; i += 2) {
        *p++ = value;
        value = ~value;
    }
    p = W_RAM;
    value = 0x5a5a;
    for (i = 0; i < W_RAM_SIZE; i += 2, p++, value = ~value) {
        if (*p != value) {
            if (errors++ > 0x20) {
                goto done;
            }
        }
    }

    p = W_RAM;
    value = 0xa5a5;
    for (i = 0; i < W_RAM_SIZE; i += 2) {
        *p++ = value;
        value = ~value;
    }
    p = W_RAM;
    value = 0xa5a5;
    for (i = 0; i < W_RAM_SIZE; i += 2, p++, value = ~value) {
        if (*p != value) {
            if (errors++ > 0x20) {
                goto done;
            }
        }
    }

done:
    if (errors != 0) {
        WL_WORK->errorFlags |= 2;
    }
}
