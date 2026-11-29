// decomp: module=arm7 addr=0x022e2d50 name=WlWork_CheckConfigCrc
// flags: -O4,s -noThumb
//
// Checks the CRC-16 of the firmware config block at work+0x318: the length at
// +2 must be 0xa4..0x1d6 (else 2); the CRC runs over length bytes from +2 and
// is compared with +0. Returns 1 on mismatch; *result gets stored | crc << 16.

typedef struct WlFwConfig {
    unsigned short crc;             /* +0x0 */
    unsigned short length;          /* +0x2 */
} WlFwConfig;

typedef struct WlWork {
    unsigned char pad0[0x318];
    WlFwConfig *fwConfig;           /* +0x318 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern unsigned int WlMem_ReadByte(const unsigned char *addr);
extern unsigned int WlMem_UpdateCrc16(unsigned int data, unsigned short crc);

int WlWork_CheckConfigCrc(unsigned int *result)
{
    WlFwConfig *config = WL_WORK->fwConfig;
    unsigned int crc;
    unsigned int length = config->length;
    const unsigned char *src;
    unsigned short stored;

    if (length < 0xa4 || length > 0x1d6) {
        return 2;
    }
    src = (const unsigned char *)&config->length;
    crc = 0;
    while (length != 0) {
        crc = WlMem_UpdateCrc16(WlMem_ReadByte(src++) & 0xff, crc);
        length--;
    }
    stored = WL_WORK->fwConfig->crc;
    if (result != 0) {
        *result = stored | (crc << 16);
    }
    return crc != stored;
}
