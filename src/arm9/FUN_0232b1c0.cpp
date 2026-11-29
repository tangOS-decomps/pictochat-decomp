//cpp
// decomp: module=unk_autoload_0 addr=0x0232b1c0 name=FUN_0232b1c0

// The Comm_EndWMScan shape registering Comm_OnDataSharingEnded through WM_EndMP.

#pragma thumb on
extern "C" {
extern int Comm_HasFailed(void);
extern int WM_EndMP(void (*)(void));
extern void Comm_SetState(int);
extern void Comm_OnDataSharingEnded(void);
void FUN_0232b1c0(void)
{
    if (Comm_HasFailed() == 0 && WM_EndMP(Comm_OnDataSharingEnded) != 2)
        Comm_SetState(0xc);
}
}
