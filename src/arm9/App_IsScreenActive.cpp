extern "C" {
// decomp: module=unk_autoload_0 addr=0x023260c4 name=App_IsScreenActive
struct S_023260c4 { int f0; int f4; };
int App_IsScreenActive(void) {
    struct S_023260c4 *g = (struct S_023260c4 *)0x0239c914;
    if (g->f4 == 2) {
        return 1;
    }
    return 0;
}

}
