//cpp
// decomp: module=unk_autoload_0 addr=0x0232c0b4 name=CommSendQueue_Release
extern "C" {
extern void CommRing_Release(char *);
extern char G_023bd878[];
void CommSendQueue_Release(void) {
    CommRing_Release(G_023bd878);
}
}
