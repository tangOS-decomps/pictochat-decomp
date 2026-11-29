extern "C" {
// decomp: module=unk_autoload_0 addr=0x0232797c name=ChatScene_IsLeaving
struct S_0232797c { int f0[4]; int f10; };
int ChatScene_IsLeaving(void) {
    struct S_0232797c *g = (struct S_0232797c *)0x0239fe68;
    if (g->f10 == 1) {
        return 1;
    }
    return 0;
}

}
