// decomp: module=unk_autoload_0 addr=0x0232cae8 name=FUN_0232cae8
#pragma thumb on
extern int WMi_CheckIdle(int);
extern void WMi_SetCallbackTable(int, int);
extern int WMi_SendCommand(int, int);

int FUN_0232cae8(int a)
{
    int r = WMi_CheckIdle(a);
    if (r == 0) {
        WMi_SetCallbackTable(1, a);
        r = WMi_SendCommand(1, 0);
        if (r == 0) r = 2;
    }
    return r;
}
