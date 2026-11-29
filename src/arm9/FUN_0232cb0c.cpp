//cpp
// decomp: module=unk_autoload_0 addr=0x0232cb0c name=FUN_0232cb0c

// Opens channel 2: claims it through WMi_CheckStateEx, configures it with `a`, then
// reports 2 when the configure step returns 0.

#pragma thumb on
extern "C" {
extern int WMi_CheckStateEx(int, int);
extern void WMi_SetCallbackTable(int, int);
extern int WMi_SendCommand(int, int);
int FUN_0232cb0c(int a)
{
    int r = WMi_CheckStateEx(1, 2);
    if (r == 0) {
        WMi_SetCallbackTable(2, a);
        r = WMi_SendCommand(2, 0);
        if (r == 0) r = 2;
    }
    return r;
}
}
