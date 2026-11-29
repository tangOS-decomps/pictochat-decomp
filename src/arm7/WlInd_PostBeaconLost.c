// decomp: module=arm7 addr=0x022dbedc name=WlInd_PostBeaconLost
// flags: -O4,s -noThumb

// Queues a "type 0x8b, length 3" indication carrying a 6-byte MAC address (the
// BSS whose beacons stopped). On allocation failure it raises error bit 1 and
// reports 0.

extern void *FUN_037c58fc(void *heap, int size);   // alloc from block pool
extern void FUN_037c5de8(void *heap, void *block); // enqueue block
extern void WlWork_RaiseError(int bits);
extern void WlMem_CopyMac(unsigned short *dst, const unsigned short *src);

typedef struct Ind {
    char pad[0xc];
    unsigned short type;   /* 0x0c */
    unsigned short len;    /* 0x0e */
    unsigned short mac[3]; /* 0x10 */
} Ind;

int WlInd_PostBeaconLost(const unsigned short *mac)
{
    Ind *c = (Ind *)FUN_037c58fc((char *)*(void **)0x0380fff4 + 0x188, 0x16);

    if (c == 0) {
        WlWork_RaiseError(1);
        return 0;
    }

    c->type = 0x8b;
    c->len = 3;
    WlMem_CopyMac(c->mac, mac);
    FUN_037c5de8((char *)*(void **)0x0380fff4 + 0x188, c);
    return 1;
}
