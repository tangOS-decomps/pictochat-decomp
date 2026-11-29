// decomp: module=unk_autoload_0 addr=0x0232cbf4 name=FUN_0232cbf4
extern int WMi_CheckStateEx(int, int);
extern void *FUN_0232c4d0(void);
extern void FUN_0232c3bc(int, int);
extern int WMi_SendCommand(int, int, int);

int FUN_0232cbf4(int a, int b)
{
    int r = WMi_CheckStateEx(1, 2);
    if (r == 0) {
        char *p = FUN_0232c4d0();
        *(short *)(p + 0x150) = 0;
        *(int *)(p + 0x14c) = 0;
        FUN_0232c3bc(8, a);
        r = WMi_SendCommand(8, 1, b);
        if (r == 0) r = 2;
    }
    return r;
}
