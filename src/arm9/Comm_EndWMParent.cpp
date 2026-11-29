//cpp
// decomp: module=unk_autoload_0 addr=0x0232ae88 name=Comm_EndWMParent

// The Comm_EndWMScan shape without the Comm_HasFailed guard, registering
// Comm_OnLinkClosed through WM_EndParent.

#pragma thumb on
extern "C" {
extern int WM_EndParent(void (*)(void));
extern void Comm_SetState(int);
extern void Comm_OnLinkClosed(void);
void Comm_EndWMParent(void)
{
    if (WM_EndParent(Comm_OnLinkClosed) != 2) Comm_SetState(0xc);
}
}
