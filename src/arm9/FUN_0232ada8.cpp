//cpp
// decomp: module=unk_autoload_0 addr=0x0232ada8 name=FUN_0232ada8

// Registers FUN_0232add0 through WM_SetParentParameter, passing the field at
// G_023bd698+0x50 as the argument.

#pragma thumb on
extern "C" {
extern int FUN_02329c00(void);
extern int WM_SetParentParameter(void (*)(void), int);
extern void Comm_SetState(int);
extern void FUN_0232add0(void);
extern int G_023bd698[];
void FUN_0232ada8(void)
{
    if (FUN_02329c00() == 0 && WM_SetParentParameter(FUN_0232add0, G_023bd698[0x14]) != 2)
        Comm_SetState(0xc);
}
}
