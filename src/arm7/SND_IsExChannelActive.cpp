//cpp
extern "C" {
// decomp: module=arm7 addr=0x022c8288 name=SND_IsExChannelActive
struct S {
    char pad[3];
    unsigned char flag : 1;
};
int SND_IsExChannelActive(struct S *p) {
    return p->flag;
}

}
