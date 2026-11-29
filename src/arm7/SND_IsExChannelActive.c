// decomp: module=arm7 addr=0x022c8288 name=SND_IsExChannelActive
typedef struct S {
    char pad[3];
    unsigned char flag : 1;
} S;
int SND_IsExChannelActive(struct S *p) {
    return p->flag;
}

