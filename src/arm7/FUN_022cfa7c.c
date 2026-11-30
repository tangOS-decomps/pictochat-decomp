// flags: -noThumb
int FUN_022cfa7c(int a) {
    int v = a >> 2;
    if ((a & 2) == 0) v += 0x19;
    return v & 0xff;
}

