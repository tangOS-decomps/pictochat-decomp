// decomp: module=arm7 addr=0x022c0bf4 name=Main_PatchBootEntry
// flags: -O4,s

// Before a reset: if the ARM9 image is one it knows, finds the routine to
// patch in this ARM7 image and either patches it in place or stages the
// patch plus Main_BootStub at 0x02fff800 and points the ARM7 entry
// (0x02fffe34) at the stub, so the patch lands after the next load.

#pragma thumb on
extern void *FUN_022c0cec(const unsigned int *pattern, int count, int offset);
extern const unsigned int G_0380431c[];
extern const unsigned int G_03804324[];
extern const unsigned int G_03804338[];
extern const unsigned int G_0380434c[];
extern const unsigned int G_03804384[];
extern void SVC_CpuSetFast(const void *src, void *dst, unsigned int ctrl);
void Main_PatchBootEntry(void)
{
    unsigned int *hit;
    int ok;
    unsigned int *dst;
    const unsigned int *patch;
    const unsigned int *stub;
    int i;
    unsigned int target;
    unsigned int base;

    hit = FUN_022c0cec(G_0380431c, 2, -4);
    if (hit == 0) {
        ok = 0;
    } else if (*hit >= 0x03000000) {
        if (*hit < 0x03004f4c)
            goto good;
        ok = 0;
    } else {
        if (*hit < 0x02027533)
            goto good;
        ok = 0;
    }
    goto done;
good:
    ok = 1;
done:
    if (ok == 0)
        return;

    patch = G_03804338;
    hit = FUN_022c0cec(G_03804384, 14, 0x18);
    if (hit == 0) {
        patch = G_03804324;
        hit = FUN_022c0cec(G_0380434c, 14, 4);
    }
    if (hit == 0)
        return;

    if (*(unsigned char *)0x02fff87a == 1) {
        SVC_CpuSetFast(patch, hit, 5);
        return;
    }
    if (*(unsigned short *)0x02fffc40 == 2)
        base = *(unsigned int *)0x02fffe38;
    else
        base = *(unsigned int *)0x02fff860;
    target = (unsigned int)hit - 0x022c0000 + base;

    dst = (unsigned int *)0x02fff800;
    stub = (const unsigned int *)0x037f87f8;
    for (i = 0; i < 5; i++)
        *dst++ = *patch++;
    *dst++ = target;
    *dst++ = *(unsigned int *)0x02fffe34;
    for (i = 0; i < 10; i++)
        *dst++ = *stub++;
    *(unsigned int *)0x02fffe34 = 0x02fff81c;
}
