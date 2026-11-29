// decomp: module=arm7 addr=0x022d7f90 name=WlParam_UpdateGameInfo
// flags: -O4,s -noThumb

// Replaces the running parent's beacon game info (at most 0x80 bytes) and
// flags it for the next beacon (+0x3e8). When bit 0 of +0x3e6 is set the
// buffer gets a leading 0xff byte and the data is copied byte by byte with
// the 16-bit-safe helpers; otherwise the data and its length byte are copied
// in one go. Longer data is rejected with code 4.

typedef struct WlGameInfoParam {
    unsigned char pad[0x9c];
    unsigned char *buf;         /* +0x3e0 */
    unsigned short length;      /* +0x3e4 */
    unsigned short flags;       /* +0x3e6 */
    unsigned short updated;     /* +0x3e8 */
} WlGameInfoParam;

extern void FUN_037cb78c(const void *src, void *dst, unsigned int n);
extern void WlMem_WriteByte(unsigned char *dst, unsigned short value);
extern unsigned short WlMem_ReadByte(unsigned char *src);

int WlParam_UpdateGameInfo(unsigned short length, unsigned char *data)
{
    WlGameInfoParam *p = (WlGameInfoParam *)(*(unsigned char **)0x0380fff4 + 0x344);

    if (length > 0x80) {
        return 4;
    }
    if (length != 0) {
        if (p->flags & 1) {
            unsigned char *dst = p->buf;
            unsigned int i;

            WlMem_WriteByte(dst, 0xff);
            dst++;
            for (i = 0; i < length; i++) {
                WlMem_WriteByte(dst, WlMem_ReadByte(data));
                dst++;
                data++;
            }
        } else {
            FUN_037cb78c(data, p->buf, length + 1);
        }
    }
    p->length = length;
    p->updated = 1;
    return 0;
}
