// decomp: module=arm7 addr=0x022dbf50 name=WlInd_PostBeaconSend
// flags: -O4,s -noThumb

// Queues an empty "type 0x8c" indication (a beacon went out). On allocation
// failure it raises error bit 1 and reports 0.

extern void *FUN_037c58fc(void *heap, int size);   // alloc from block pool
extern void FUN_037c5de8(void *heap, void *block); // enqueue block
extern void WlWork_RaiseError(int bits);

typedef struct Ind {
    char pad[0xc];
    unsigned short type;   /* 0x0c */
    unsigned short len;    /* 0x0e */
} Ind;

int WlInd_PostBeaconSend(void)
{
    Ind *c = (Ind *)FUN_037c58fc((char *)*(void **)0x0380fff4 + 0x188, 0x10);

    if (c == 0) {
        WlWork_RaiseError(1);
        return 0;
    }

    c->type = 0x8c;
    c->len = 0;
    FUN_037c5de8((char *)*(void **)0x0380fff4 + 0x188, c);
    return 1;
}
