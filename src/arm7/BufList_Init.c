// decomp: module=arm7 addr=0x022d6c8c name=BufList_Init
// flags: -noThumb -O4,s

typedef struct S_022d6c8c {
    int f0;
    int f4;
    unsigned short f8;
    unsigned short fa;
} S_022d6c8c;

void BufList_Init(struct S_022d6c8c *s, unsigned short val) {
    s->f0 = -1;
    s->f4 = -1;
    s->f8 = 0;
    s->fa = val;
}
