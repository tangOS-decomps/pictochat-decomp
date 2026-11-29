// decomp: module=unk_autoload_0 addr=0x0232cae8 name=FUN_0232cae8
#pragma thumb on
extern int WMi_CheckIdle(int);
extern void FUN_0232c3bc(int, int);
extern int WMi_SendCommand(int, int);

int FUN_0232cae8(int a)
{
    int r = WMi_CheckIdle(a);
    if (r == 0) {
        FUN_0232c3bc(1, a);
        r = WMi_SendCommand(1, 0);
        if (r == 0) r = 2;
    }
    return r;
}
