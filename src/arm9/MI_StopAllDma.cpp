//cpp
// decomp: module=unk_autoload_0 addr=0x023373a8 name=MI_StopAllDma

// Calls MI_StopDma for channels 0 through 3.

#pragma thumb on
extern "C" {
extern void MI_StopDma(int);
void MI_StopAllDma(void)
{
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
}
}
