// decomp: module=arm7 addr=0x022ce1d8 name=FUN_022ce1d8
// flags: -O4,s -noThumb

typedef struct Rec {
    unsigned char pad0[0xe];
    unsigned short idx;     /* +0x0e */
    unsigned short pad1[2]; /* +0x10, +0x12 */
    unsigned short tbl[1];  /* +0x14 */
} Rec;

extern char G_023180dc[];
extern char G_02318134[];

extern void FUN_037c9e90(void *, int, int);
extern void FUN_037c9f1c(void *, Rec **, int);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(void);
extern void FUN_022ce250(void);
extern void FUN_037cb674(void);

Rec *FUN_022ce1d8(int a)
{
    Rec *p;

    FUN_037c9e90(G_023180dc, a, 1);
    FUN_037c9f1c(G_02318134, &p, 1);

    if (p->tbl[p->idx] == 0xe) {
        unsigned short *m = FUN_037d14bc();
        m[0] = 0x80;
        m[1] = 0x13;
        m[2] = 0x18;
        FUN_037d1464();
        FUN_022ce250();
        FUN_037cb674();
    }

    return p;
}
