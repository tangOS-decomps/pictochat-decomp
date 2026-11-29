//cpp
// decomp: module=unk_autoload_0 addr=0x0232b1c0 name=FUN_0232b1c0

// The FUN_0232a16c shape registering Comm_OnDataSharingEnded through WM_EndMP.

#pragma thumb on
extern "C" {
extern int FUN_02329c00(void);
extern int WM_EndMP(void (*)(void));
extern void Comm_SetState(int);
extern void Comm_OnDataSharingEnded(void);
void FUN_0232b1c0(void)
{
    if (FUN_02329c00() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(0xc);
}
}
