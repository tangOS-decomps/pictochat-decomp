extern "C" {
// decomp: module=unk_autoload_0 addr=0x0232a9f8 name=CommLink_DumpPeerTable
struct Elem0232a9f8 { unsigned short f0; char pad[4]; };
unsigned short CommLink_DumpPeerTable(void) {
    unsigned short v;
    int i;
    volatile struct Elem0232a9f8 *p = (volatile struct Elem0232a9f8 *)0x023bd7b4;
    for (i = 0; i < 16; i++) {
        v = p->f0;
        p++;
    }
    return v;
}

}
