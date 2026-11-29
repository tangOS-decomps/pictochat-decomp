//cpp
// decomp: module=unk_autoload_0 addr=0x0232ade8 name=FUN_0232ade8

// Registers Comm_OnParentEvent through WM_StartParent, zeroing the field at
// G_023bd698+0x58 before registering.

#pragma thumb on
extern "C" {
extern int FUN_02329c00(void);
extern int WM_StartParent(void (*)(void), int);
extern void Comm_SetState(int);
extern void Comm_OnParentEvent(void);
extern int G_023bd698[];
void FUN_0232ade8(void)
{
    if (FUN_02329c00() == 0)
    {
        G_023bd698[0x16] = 0;
        if (WM_StartParent(Comm_OnParentEvent, 0) != 2)
            Comm_SetState(0xc);
    }
}
}
