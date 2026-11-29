// decomp: module=arm7 addr=0x022d3b3c name=WMSP_GetWirelessCounter
// flags: -O4,s -noThumb

typedef struct Src {
    unsigned char pad0[4];
    unsigned short stat;      /* +0x04 */
    unsigned short pad1;
    unsigned char body[0xb4]; /* +0x08 */
} Src;

typedef struct Pkt {
    unsigned short kind;      /* +0x00 */
    unsigned short ok;        /* +0x02 */
    unsigned short code;      /* +0x04 */
    unsigned short err;       /* +0x06 */
    unsigned char body[0xb4]; /* +0x08 */
} Pkt;

extern Src *FUN_022d0948(void *work);
extern Pkt *FUN_037d14bc(void);
extern void FUN_037d1464(Pkt *);
extern void FUN_037cb78c(const void *src, void *dst, unsigned int size);

void WMSP_GetWirelessCounter(void)
{
    unsigned short stat;
    Src *src;
    unsigned char work[0x200];

    src = FUN_022d0948(work);
    stat = src->stat;

    if (stat != 0) {
        Pkt *p = FUN_037d14bc();
        p->kind = 0x20;
        p->ok = 1;
        p->code = 0x307;
        p->err = stat;
        FUN_037d1464(p);
    } else {
        Pkt *p = FUN_037d14bc();
        p->kind = 0x20;
        p->ok = 0;
        FUN_037cb78c(src->body, p->body, 0xb4);
        FUN_037d1464(p);
    }
}
