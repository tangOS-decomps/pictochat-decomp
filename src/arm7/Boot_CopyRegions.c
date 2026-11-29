// decomp: module=arm7 addr=0x022c0264 name=Boot_CopyRegions
// flags: -O4,s

// Walks the three 16-byte region records that follow the 0xc-byte header of
// `set` and copies each one whose one-bit `flag` matches the caller's
// (src -> dst, size bytes) when src and dst differ. The bl goes through the
// Thumb->ARM veneer at 0x022c029c to the word-copy routine that is autoloaded
// from 0x022c024c to 0x0380f600.

#pragma thumb on

typedef struct Region {
    int src;
    int dst;
    void *size;
    unsigned int flag : 1;
} Region;

typedef struct RegionSet {
    char header[0xc];
    Region ch[3];
} RegionSet;

extern void FUN_022c029c(int src, int dst, void *size);

void Boot_CopyRegions(RegionSet *set, unsigned int flag)
{
    int i;

    if (set == 0) return;

    for (i = 0; i < 3; i++) {
        Region *c = &set->ch[i];
        if (c->flag == flag) {
            if (c->src != c->dst)
                FUN_022c029c(c->src, c->dst, c->size);
        }
    }
}
