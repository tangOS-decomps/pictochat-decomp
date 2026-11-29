// decomp: module=arm7 addr=0x022dbc7c name=FUN_022dbc7c
// flags: -O4,s -noThumb
//
// Posts indication 0x86 (length 0x15) carrying a BSSID, a 12-bit sequence
// value and the SSID from an SSID element (zero padded to 32 bytes). Raises
// work error bit 1 if the indication block cannot be allocated.

typedef struct WlSsidInd {
    unsigned char header[0xc];
    unsigned short code;            /* +0x0c */
    unsigned short length;          /* +0x0e */
    unsigned short bssid[3];        /* +0x10 */
    unsigned short seq;             /* +0x16 */
    unsigned short ssidLength;      /* +0x18 */
    unsigned char ssid[0x20];       /* +0x1a */
} WlSsidInd;

typedef struct WlWork {
    unsigned char pad0[0x188];
    unsigned char indQueue[1];      /* +0x188 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void *FUN_037c58fc(void *pool, int size);
extern void FUN_037c5de8(void *pool, void *msg);
extern void FUN_022d9088(int bits);
extern void FUN_022d811c(unsigned short *dst, const unsigned short *src);
extern unsigned int FUN_022d8d6c(const unsigned char *addr);
extern void FUN_022d8d40(unsigned char *addr, unsigned int value);

int FUN_022dbc7c(const unsigned short *bssid, unsigned int seq, const unsigned char *ssidIe)
{
    WlSsidInd *ind;
    unsigned int i;

    ind = FUN_037c58fc(WL_WORK->indQueue, sizeof(WlSsidInd));
    if (ind == 0) {
        FUN_022d9088(1);
        return 0;
    }
    ind->code = 0x86;
    ind->length = 0x15;
    FUN_022d811c(ind->bssid, bssid);
    ind->seq = seq & 0xfff;
    ind->ssidLength = FUN_022d8d6c(ssidIe + 1);

    for (i = 0; i < ind->ssidLength; i++) {
        if (i >= 0x20) {
            break;
        }
        FUN_022d8d40(ind->ssid + i, FUN_022d8d6c(ssidIe + 2 + i));
    }
    for (; i < 0x20; i++) {
        FUN_022d8d40(ind->ssid + i, 0);
    }
    FUN_037c5de8(WL_WORK->indQueue, ind);
    return 1;
}
