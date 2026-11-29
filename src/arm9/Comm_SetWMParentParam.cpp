//cpp
// decomp: module=unk_autoload_0 addr=0x0232ada8 name=Comm_SetWMParentParam

// Registers Comm_OnParentParamSet through WM_SetParentParameter, passing the field at
// G_023bd698+0x50 as the argument.

#pragma thumb on
extern "C" {
extern int Comm_HasFailed(void);
extern int WM_SetParentParameter(void (*)(void), int);
extern void Comm_SetState(int);
extern void Comm_OnParentParamSet(void);
extern int G_023bd698[];
void Comm_SetWMParentParam(void)
{
    if (Comm_HasFailed() == 0 && WM_SetParentParameter(Comm_OnParentParamSet, G_023bd698[0x14]) != 2)
        Comm_SetState(0xc);
}
}
