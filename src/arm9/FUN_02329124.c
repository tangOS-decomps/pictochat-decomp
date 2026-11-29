// decomp: module=unk_autoload_0 addr=0x02329124 name=FUN_02329124
extern int Comm_GetState(int);

int FUN_02329124(int a) {
    int r = Comm_GetState(a);
    switch (r) {
    case 0xc:
    case 0xd:
        return 1;
    case 0xe:
        return 2;
    default:
        return 0;
    }
}
