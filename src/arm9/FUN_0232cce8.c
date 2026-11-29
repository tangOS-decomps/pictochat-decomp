// decomp: module=unk_autoload_0 addr=0x0232cce8 name=FUN_0232cce8
#pragma thumb on
extern int WMi_CheckStateEx(int, int);
extern void WMi_SetCallbackTable(int, int);
extern int WMi_SendCommand(int, int);

int FUN_0232cce8(int a)
{
    int r = WMi_CheckStateEx(1, 5);
    if (r == 0) {
        WMi_SetCallbackTable(11, a);
        r = WMi_SendCommand(11, 0);
        if (r == 0) r = 2;
    }
    return r;
}
